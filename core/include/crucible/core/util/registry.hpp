#pragma once

#include <crucible/core/util/buffered_modif.hpp>
#include <crucible/core/util/error.hpp>
#include <crucible/core/util/utility.hpp>

#include <array>
#include <memory>
#include <optional>
#include <stdexcept>
#include <shared_mutex>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace crucible::core
{

namespace detail
{

// TODO allow recursive locking

template<typename R>
class WriteLock;

template<typename R>
class ReadLock;

template<typename R>
class WriteViewBase;

template<typename R>
class ReadViewBase;

template<typename R>
class WriteView
    : public WriteViewBase<R>
{
    static_assert(kFalse<R>);
};

template<typename R>
class ReadView
    : public ReadViewBase<R>
{
    static_assert(kFalse<R>);
};

template<typename R>
class WriteIterator;

template<typename R>
class ReadIterator;

template<typename R>
class WriteRange;

template<typename R>
class ReadRange;

} // crucible::core::detail

template<typename R>
class RegistryElementObserver
{
public:
    using Element = typename R::ElementType;
    using Handle = typename R::HandleType;

private:
    R* registry_;
    std::vector<Handle> listening_to_;

public:
    RegistryElementObserver(detail::WriteView<R> view)
        : registry_(&view.registry())
    {
    }

    RegistryElementObserver(const RegistryElementObserver& o)
        : registry_(o.registry_)
    {
        for (Handle h : o.listening_to_)
            add_handle(h);
    }

    RegistryElementObserver(RegistryElementObserver&& o) noexcept
        : registry_(o.registry_)
    {
        for (Handle h : o.listening_to_)
        {
            o.remove_handle(h);
            add_handle(h);
        }
    }

    virtual ~RegistryElementObserver()
    {
        for (Handle h : listening_to_)
            remove_handle(h);
    }

    RegistryElementObserver& operator=(const RegistryElementObserver& o)
    {
        if (this != &o)
        {
            for (Handle h : listening_to_)
                remove_handle(h);

            registry_ = o.registry_;

            for (Handle h : o.listening_to_)
                add_handle(h);
        }

        return *this;
    }

    RegistryElementObserver& operator=(RegistryElementObserver&& o) noexcept
    {
        if (this != &o)
        {
            for (Handle h : listening_to_)
                remove_handle(h);

            registry_ = o.registry_;

            for (Handle h : o.listening_to_)
            {
                o.remove_handle(h);
                add_handle(h);
            }
        }

        return *this;
    }

    void add_handle(Handle handle)
    {
        if (std::find(listening_to_.begin(), listening_to_.end(), handle) == listening_to_.end())
        {
            listening_to_.push_back(handle);
            registry_->write()().add_element_observer(handle, this);
        }
    }

    bool remove_handle(Handle handle)
    {
        auto it = std::find(listening_to_.begin(), listening_to_.end(), handle);
        if (it != listening_to_.end())
        {
            listening_to_.erase(it);
            registry_->write()().remove_element_observer(handle, this);
            return true;
        }
        else
            return false;
    }

    virtual void on_remove(Handle handle)
    {
        listening_to_.erase(std::find(listening_to_.begin(), listening_to_.end(), handle));
    }

    virtual void on_modify(Handle handle, const Element& modified)
    {
    }
};

template<typename R>
class RegistryObserver
{
public:
    using Element = typename R::ElementType;
    using Handle = typename R::HandleType;

private:
    R* registry_;

public:
    RegistryObserver(detail::WriteView<R> view)
        : registry_(&view.registry())
    {
        view.add_observer(this);
    }

    RegistryObserver(const RegistryObserver& o)
        : registry_(o.registry_)
    {
        if (registry_)
            registry_->write()().add_observer(this);
    }

    RegistryObserver(RegistryObserver&& o) noexcept
        : registry_(o.registry_)
    {
        if (registry_)
            registry_->write()().add_observer(this);
    }

    virtual ~RegistryObserver()
    {
        if (registry_)
            registry_->write()().remove_observer(this);
    }

    RegistryObserver& operator=(const RegistryObserver& o)
    {
        if (this != &o && registry_ != o.registry_)
        {
            registry_->write()().remove_observer(this);
            registry_ = o.registry_;
            registry_->write()().add_observer(this);
        }

        return *this;
    }

    RegistryObserver& operator=(RegistryObserver&& o) noexcept
    {
        if (this != &o && registry_ != o.registry_)
        {
            registry_->write()().remove_observer(this);
            registry_ = o.registry_;
            registry_->write()().add_observer(this);
        }

        return *this;
    }

    virtual void on_create(Handle handle, const Element& created)
    {
    }

    virtual void on_modify(Handle handle, const Element& modified)
    {
    }

    virtual void on_remove(Handle handle)
    {
    }

    virtual void on_clear()
    {
    }
};

template<typename Derived, typename Element, typename Handle>
class Registry
{
public:
    using ElementType = Element;
    using HandleType = Handle;

    using WriteLock = detail::WriteLock<Derived>;
    using ReadLock = detail::ReadLock<Derived>;
    using WriteView = detail::WriteView<Derived>;
    using ReadView = detail::ReadView<Derived>;

    struct SetCallback
    {
        Derived& registry;
        Handle handle;

        void operator()(const Element& el)
        {
            registry.on_modify_unsafe(handle, el);
        }
    };

private:
    using Mutex = std::shared_mutex;

    friend class WriteView;
    friend class ReadView;
    friend class WriteLock;
    friend class ReadLock;

    friend class detail::WriteViewBase<Derived>;
    friend class detail::ReadViewBase<Derived>;
    friend class detail::WriteIterator<Derived>;
    friend class detail::ReadIterator<Derived>;

    struct Slot
    {
        std::optional<Element> el;
        Handle next_free = 0;
    };

    struct Page
    {
        constexpr static inline size_t kSize = 256;

        std::array<Slot, kSize> my_slots{};
        size_t filled = 0;
    };

    mutable Mutex mutex_;
    std::vector<std::unique_ptr<Page>> pages_;
    Handle free_head_ = 0;
    size_t count_ = 0;
    std::unordered_map<Handle, std::unordered_set<RegistryElementObserver<Derived>*>> element_observers_;
    std::unordered_set<RegistryObserver<Derived>*> observers_;

public:
    Registry()
    {
        pages_.emplace_back(std::make_unique<Page>());
    }

    WriteLock write()
    {
        return WriteLock(static_cast<Derived&>(*this));
    }

    ReadLock read() const
    {
        return ReadLock(static_cast<const Derived&>(*this));
    }

private:
    Handle add_unsafe(Element el)
    {
        auto [handle, element] = add_silent_unsafe(std::move(el));
        on_add_unsafe(handle, *element);
        return handle;
    }

    std::pair<Handle, Element*> add_silent_unsafe(Element el)
    {
        Handle handle;

        if (free_head_ != 0)
        {
            handle = free_head_;
            size_t page_index, slot_index;
            get_indexes(handle, page_index, slot_index);
            free_head_ = pages_[page_index]->my_slots[slot_index].next_free;
        }
        else
        {
            if (pages_.back()->filled == Page::kSize)
                pages_.emplace_back(std::make_unique<Page>());

            Page& page = *pages_.back();
            handle = static_cast<Handle>((pages_.size() - 1) * Page::kSize + pages_.back()->filled + 1);
            ++page.filled;
        }

        size_t page_index, slot_index;
        get_indexes(handle, page_index, slot_index);
        Slot& slot = pages_[page_index]->my_slots[slot_index];
        slot.el.emplace(std::move(el));
        slot.next_free = 0;

        ++count_;
        return std::make_pair(handle, &*slot.el);
    }

    void on_add_unsafe(Handle handle, const Element& el)
    {
        for (RegistryObserver<Derived>* observer : observers_)
            observer->on_create(handle, el);
    }
    
    bool insert_unsafe(Handle handle, Element el)
    {
        if (!insert_raw_unsafe(handle, std::move(el)))
            return false;

        rebuild_unsafe();
        return true;
    }

    bool insert_raw_unsafe(Handle handle, Element el)
    {
        size_t page_index, slot_index;
        if (!get_indexes(handle, page_index, slot_index))
            return false;

        while (pages_.size() <= page_index)
        {
            if (!pages_.empty())
                pages_.back()->filled = Page::kSize;

            pages_.emplace_back(std::make_unique<Page>());
        }

        Page& page = *pages_[page_index];
        Slot& slot = page.my_slots[slot_index];

        if (slot.el)
            return false;

        page.filled = std::max(page.filled, slot_index + 1);
        slot.el.emplace(std::move(el));
        slot.next_free = 0;

        for (RegistryObserver<Derived>* observer : observers_)
            observer->on_create(handle, *slot.el);

        ++count_;
        return true;
    }

    void rebuild_unsafe()
    {
        free_head_ = 0;

        for (size_t p = pages_.size(); p > 0;)
        {
            Page& page = *pages_[--p];

            for (size_t s = page.filled; s > 0;)
            {
                Slot& slot = page.my_slots[--s];

                if (!slot.el)
                {
                    slot.next_free = free_head_;
                    free_head_ = static_cast<Handle>(p * Page::kSize + s + 1);
                }
                else
                    slot.next_free = 0;
            }
        }
    }

    bool remove_unsafe(Handle handle)
    {
        if (auto* slot = try_get_slot_unsafe(handle))
        {
            slot->el.reset();
            slot->next_free = free_head_;
            free_head_ = handle;

            if (auto it = element_observers_.find(handle); it != element_observers_.end())
            {
                for (RegistryElementObserver<Derived>* observer : it->second)
                    observer->on_remove(handle);
            }

            for (RegistryObserver<Derived>* observer : observers_)
                observer->on_remove(handle);

            --count_;
            return true;
        }
        else
            return false;
    }

    bool exists_unsafe(Handle handle) const
    {
        return try_get_slot_unsafe(handle) != nullptr;
    }

    const Element& get_unsafe(Handle handle) const
    {
        return *get_slot_unsafe(handle).el;
    }

    auto set_unsafe(Handle handle)
    {
        return BufferedModif<Element, SetCallback>(
            *get_slot_unsafe(handle).el,
            SetCallback{ .registry = static_cast<Derived&>(*this), .handle = handle });
    }

    Element& set_silent_unsafe(Handle handle)
    {
        return *get_slot_unsafe(handle).el;
    }

    void on_modify_unsafe(Handle handle, const Element& el)
    {
        if (auto it = element_observers_.find(handle); it != element_observers_.end())
        {
            for (RegistryElementObserver<Derived>* observer : it->second)
                observer->on_modify(handle, el);
        }

        for (RegistryObserver<Derived>* observer : observers_)
            observer->on_modify(handle, el);
    }

    size_t size_unsafe() const
    {
        return count_;
    }

    void clear_unsafe()
    {
        free_head_ = 0;
        count_ = 0;

        for (size_t page_index = pages_.size(); page_index-- > 0;)
        {
            Page& page = *pages_[page_index];

            for (size_t slot_index = page.filled; slot_index-- > 0;)
            {
                Slot& slot = page.my_slots[slot_index];

                slot.el.reset();
                slot.next_free = free_head_;

                free_head_ = static_cast<Handle>(
                    page_index * Page::kSize + slot_index + 1);
            }
        }

        for (RegistryObserver<Derived>* observer : observers_)
            observer->on_clear();
    }

    Handle peek_next_handle_unsafe() const
    {
        if (free_head_ != 0)
            return free_head_;
        else
        {
            size_t page_count = pages_.size();
            size_t last_page_filled = pages_.back()->filled;
            if (pages_.back()->filled == Page::kSize)
            {
                ++page_count;
                last_page_filled = 0;
            }

            return static_cast<Handle>((page_count - 1) * Page::kSize + last_page_filled + 1);
        }
    }

    Handle max_handle_unsafe() const
    {
        return static_cast<Handle>((pages_.size() - 1) * Page::kSize + pages_.back()->filled);
    }

    bool get_indexes(Handle handle, size_t& page_index, size_t& slot_index) const
    {
        if (handle == 0)
            return false;

        --handle;
        page_index = static_cast<size_t>(handle / Page::kSize);
        slot_index = handle - page_index * Page::kSize;
        return true;
    }

    const Slot* try_get_slot_unsafe(Handle handle) const
    {
        size_t page_index, slot_index;
        if (!get_indexes(handle, page_index, slot_index))
            return nullptr;

        if (page_index >= pages_.size())
            return nullptr;

        const Slot& slot = pages_[page_index]->my_slots[slot_index];
        return slot.el ? &slot : nullptr;
    }

    Slot* try_get_slot_unsafe(Handle handle)
    {
        size_t page_index, slot_index;
        if (!get_indexes(handle, page_index, slot_index))
            return nullptr;

        if (page_index >= pages_.size())
            return nullptr;

        Slot& slot = pages_[page_index]->my_slots[slot_index];
        return slot.el ? &slot : nullptr;
    }

    const Slot& get_slot_unsafe(Handle handle) const
    {
        if (auto* slot = try_get_slot_unsafe(handle))
            return *slot;
        else
            throw std::logic_error("Handle does not exist");
    }

    Slot& get_slot_unsafe(Handle handle)
    {
        if (auto* slot = try_get_slot_unsafe(handle))
            return *slot;
        else
            throw std::logic_error("Handle does not exist");
    }

    void add_element_observer(Handle handle, RegistryElementObserver<Derived>* observer)
    {
        element_observers_[handle].insert(observer);
    }

    void remove_element_observer(Handle handle, RegistryElementObserver<Derived>* observer)
    {
        if (auto obs = element_observers_.find(handle); obs != element_observers_.end())
        {
            obs->second.erase(observer);
            if (obs->second.empty())
                element_observers_.erase(obs);
        }
    }

    void add_observer(RegistryObserver<Derived>* observer)
    {
        observers_.insert(observer);
    }

    void remove_observer(RegistryObserver<Derived>* observer)
    {
        observers_.erase(observer);
    }
};

namespace detail
{

template<typename R>
class WriteLock
{
protected:
    R* registry_;

private:
    std::unique_lock<typename R::Mutex> lock_;

public:
    WriteLock(R& registry)
        : registry_(&registry)
        , lock_(registry.mutex_)
    {
    }

    WriteLock(const WriteLock&) = delete;

    WriteLock(WriteLock&& o) noexcept
        : registry_(o.registry_)
        , lock_(std::move(o.lock_))
    {
        o.registry_ = nullptr;
    }

    WriteLock& operator=(const WriteLock&) = delete;

    WriteLock& operator=(WriteLock&& o) noexcept
    {
        if (this != &o)
        {
            registry_ = o.registry_;
            lock_ = std::move(o.lock_);
            o.registry_ = nullptr;
        }

        return *this;
    }

    WriteView<R> operator()()
    {
        return mut();
    }

    ReadView<R> operator()() const
    {
        return immut();
    }

    WriteView<R> mut() const
    {
        if (registry_ == nullptr)
            throw Error("Null pointer");

        if (!lock_.owns_lock())
            throw Error("WriteLock does not own the mutex");

        return WriteView<R>(*registry_);
    }

    ReadView<R> immut() const
    {
        return ReadView<R>(mut());
    }
};

template<typename R>
class ReadLock
{
    const R* registry_;
    std::shared_lock<typename R::Mutex> lock_;

public:
    ReadLock(const R& registry)
        : registry_(&registry)
        , lock_(registry.mutex_)
    {
    }

    ReadLock(const ReadLock&) = delete;

    ReadLock(ReadLock&& o) noexcept
        : registry_(o.registry_)
        , lock_(std::move(o.lock_))
    {
        o.registry_ = nullptr;
    }

    ReadLock& operator=(const ReadLock&) = delete;

    ReadLock& operator=(ReadLock&& o) noexcept
    {
        if (this != &o)
        {
            registry_ = o.registry_;
            lock_ = std::move(o.lock_);
            o.registry_ = nullptr;
        }

        return *this;
    }

    ReadView<R> operator()() const
    {
        return immut();
    }

    ReadView<R> immut() const
    {
        if (registry_ == nullptr)
            throw Error("Null pointer");

        if (!lock_.owns_lock())
            throw Error("ReadLock does not own the mutex");

        return ReadView<R>(*registry_);
    }
};

template<typename R>
class WriteViewBase
{
    friend class WriteLock<R>;
    friend class ReadViewBase<R>;
    friend class ReadView<R>;
    friend class RegistryElementObserver<R>;
    friend class RegistryObserver<R>;

public:
    using Element = typename R::ElementType;
    using Handle = typename R::HandleType;

protected:
    R& registry_;

    WriteViewBase(R& registry)
        : registry_(registry)
    {
    }

public:
    WriteViewBase(const WriteViewBase&) = default;
    WriteViewBase(WriteViewBase&&) = default;

    operator ReadView<R>() const
    {
        return read();
    }

    ReadView<R> read() const
    {
        return ReadView<R>(registry_);
    }

    R& registry()
    {
        return registry_;
    }

    Handle add(Element el)
    {
        return registry_.add_unsafe(std::move(el));
    }

    bool remove(Handle handle)
    {
        return registry_.remove_unsafe(handle);
    }

    auto set(Handle handle)
    {
        return registry_.set_unsafe(handle);
    }

    WriteRange<R> range()
    {
        return WriteRange<R>(registry_);
    }

    void clear()
    {
        registry_.clear_unsafe();
    }

protected:
    bool insert(Handle handle, Element el)
    {
        return registry_.insert_unsafe(handle, std::move(el));
    }

    bool insert_raw(Handle handle, Element el)
    {
        return registry_.insert_raw_unsafe(handle, std::move(el));
    }

    void rebuild()
    {
        registry_.rebuild_unsafe();
    }

private:
    void add_element_observer(Handle handle, RegistryElementObserver<R>* observer)
    {
        registry_.add_element_observer(handle, observer);
    }

    void remove_element_observer(Handle handle, RegistryElementObserver<R>* observer)
    {
        registry_.remove_element_observer(handle, observer);
    }

    void add_observer(RegistryObserver<R>* observer)
    {
        registry_.add_observer(observer);
    }

    void remove_observer(RegistryObserver<R>* observer)
    {
        registry_.remove_observer(observer);
    }
};

template<typename R>
class ReadViewBase
{
    friend class ReadLock<R>;
    friend class WriteViewBase<R>;

public:
    using Element = typename R::ElementType;
    using Handle = typename R::HandleType;

protected:
    const R& registry_;

    ReadViewBase(const R& registry)
        : registry_(registry)
    {
    }

public:
    ReadViewBase(const WriteViewBase<R>& v)
        : registry_(v.registry_)
    {
    }

    ReadViewBase(const ReadViewBase&) = default;
    ReadViewBase(ReadViewBase&&) = default;

    const R& registry() const
    {
        return registry_;
    }

    bool exists(Handle handle) const
    {
        return registry_.exists_unsafe(handle);
    }

    const Element& get(Handle handle) const
    {
        return registry_.get_unsafe(handle);
    }

    ReadRange<R> range() const
    {
        return ReadRange<R>(registry_);
    }

    size_t size() const
    {
        return registry_.size_unsafe();
    }

    Handle peek_next_handle() const
    {
        return registry_.peek_next_handle_unsafe();
    }

    Handle max_handle() const
    {
        return registry_.max_handle_unsafe();
    }
};

template<typename R>
class WriteIterator
{
public:
    using Element = typename R::ElementType;
    using Handle = typename R::HandleType;

    struct Entry
    {
        Handle handle;
        BufferedModif<Element, typename R::SetCallback> element;
    };

private:
    R& registry_;
    Handle handle_ = 0;
    Handle max_handle_ = 0;

public:
    WriteIterator(R& registry, bool at_start)
        : registry_(registry)
        , max_handle_(registry.max_handle_unsafe())
    {
        if (at_start)
            advance();
        else
            handle_ = max_handle_ + 1;
    }

    WriteIterator& operator++()
    {
        advance();
        return *this;
    }

    Entry operator*()
    {
        return Entry{
            .handle = handle_,
            .element = registry_.set_unsafe(handle_)
        };
    }

    bool operator!=(const WriteIterator& o) const
    {
        return handle_ != o.handle_;
    }

private:
    void advance()
    {
        while (handle_ <= max_handle_)
        {
            if (registry_.exists_unsafe(++handle_))
                break;
        }
    }
};

template<typename R>
class ReadIterator
{
public:
    using Element = typename R::ElementType;
    using Handle = typename R::HandleType;

    struct Entry
    {
        Handle handle;
        const Element& element;
    };

private:
    const R& registry_;
    Handle handle_ = 0;
    Handle max_handle_ = 0;

public:
    ReadIterator(const R& registry, bool at_start)
        : registry_(registry)
        , max_handle_(registry.max_handle_unsafe())
    {
        if (at_start)
            advance();
        else
            handle_ = max_handle_ + 1;
    }

    ReadIterator& operator++()
    {
        advance();
        return *this;
    }

    Entry operator*() const
    {
        return Entry{
            .handle = handle_,
            .element = registry_.get_unsafe(handle_)
        };
    }

    bool operator!=(const ReadIterator& o) const
    {
        return handle_ != o.handle_;
    }

private:
    void advance()
    {
        while (handle_ <= max_handle_)
        {
            if (registry_.exists_unsafe(++handle_))
                break;
        }
    }
};

template<typename R>
class WriteRange
{
    friend class WriteViewBase<R>;
    friend class WriteView<R>;

    R& registry_;

private:
    WriteRange(R& registry)
        : registry_(registry)
    {
    }

public:
    WriteIterator<R> begin() const
    {
        return WriteIterator<R>(registry_, true);
    }

    WriteIterator<R> end() const
    {
        return WriteIterator<R>(registry_, false);
    }
};

template<typename R>
class ReadRange
{
    friend class WriteViewBase<R>;
    friend class ReadViewBase<R>;
    friend class WriteView<R>;
    friend class ReadView<R>;

    const R& registry_;

private:
    ReadRange(const R& registry)
        : registry_(registry)
    {
    }

public:
    ReadIterator<R> begin() const
    {
        return ReadIterator<R>(registry_, true);
    }

    ReadIterator<R> end() const
    {
        return ReadIterator<R>(registry_, false);
    }
};

} // crucible::core::detail

} // crucible::core

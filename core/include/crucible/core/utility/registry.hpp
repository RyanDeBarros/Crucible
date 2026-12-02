#pragma once

#include <crucible/core/utility/utility.hpp> // TODO rename folder to "util"

#include <array>
#include <memory>
#include <optional>
#include <stdexcept>
#include <mutex>
#include <vector>

namespace crucible::core
{

namespace detail
{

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

private:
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

    mutable std::mutex mutex_; // TODO use shared_mutex and allow multiple simultaneous ReadLocks
    std::vector<std::unique_ptr<Page>> pages_;
    Handle free_head_ = 0;
    size_t count_ = 0;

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
        return handle;
    }

    bool remove_unsafe(Handle handle)
    {
        if (auto* slot = try_get_slot_unsafe(handle))
        {
            slot->el.reset();
            slot->next_free = free_head_;
            free_head_ = handle;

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

    Element& get_unsafe(Handle handle)
    {
        return *get_slot_unsafe(handle).el;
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
};

namespace detail
{

template<typename R>
class WriteRange
{
    friend class WriteViewBase<R>;
    friend class WriteView<R>;

    const WriteView<R>& view_;

private:
    WriteRange(const WriteView<R>& view)
        : view_(view)
    {
    }

public:
    WriteIterator<R> begin() const
    {
        return WriteIterator<R>(view_, true);
    }

    WriteIterator<R> end() const
    {
        return WriteIterator<R>(view_, false);
    }
};

template<typename R>
class ReadRange
{
    friend class ReadViewBase<R>;
    friend class ReadView<R>;

    const ReadView<R>& view_;

private:
    ReadRange(const ReadView<R>& view)
        : view_(view)
    {
    }

public:
    ReadIterator<R> begin() const
    {
        return ReadIterator<R>(view_, true);
    }

    ReadIterator<R> end() const
    {
        return ReadIterator<R>(view_, false);
    }
};

template<typename R>
class WriteViewBase
{
    friend class WriteLock<R>;
    friend class ReadViewBase<R>;
    friend class ReadView<R>;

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
    WriteViewBase(const WriteViewBase&) = delete;
    WriteViewBase(WriteViewBase&&) = delete;

    R& registry()
    {
        return registry_;
    }

    const R& registry() const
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

    bool exists(Handle handle) const
    {
        return registry_.exists_unsafe(handle);
    }

    const Element& get(Handle handle) const
    {
        return registry_.get_unsafe(handle);
    }

    Element& get(Handle handle)
    {
        return registry_.get_unsafe(handle);
    }

    WriteRange<R> write_range() const
    {
        return WriteRange<R>(static_cast<const WriteView<R>&>(*this));
    }

    ReadRange<R> read_range() const
    {
        return ReadView<R>(*this).range();
    }

    size_t size() const
    {
        return registry_.size_unsafe();
    }

    void clear()
    {
        registry_.clear_unsafe();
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
class ReadViewBase
{
    friend class ReadLock<R>;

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

    ReadViewBase(const ReadViewBase&) = delete;
    ReadViewBase(ReadViewBase&&) = delete;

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
        return ReadRange<R>(static_cast<const ReadView<R>&>(*this));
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
class WriteLock
{
protected:
    R* registry_;

private:
    std::unique_lock<std::mutex> lock_;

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
            throw std::runtime_error("Null pointer");

        if (!lock_.owns_lock())
            throw std::runtime_error("WriteLock does not own the mutex");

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
    std::unique_lock<std::mutex> lock_;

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
            throw std::runtime_error("Null pointer");

        if (!lock_.owns_lock())
            throw std::runtime_error("ReadLock does not own the mutex");

        return ReadView<R>(*registry_);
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
        Element& element;
    };

private:
    const WriteView<R>& view_;
    R& registry_;
    Handle handle_ = 0;
    Handle max_handle_ = 0;

public:
    WriteIterator(const WriteView<R>& view, bool at_start)
        : view_(view)
        , registry_(view.registry())
        , max_handle_(view.max_handle())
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

    Entry operator*() const
    {
        return Entry{
            .handle = handle_,
            .element = view_.get(handle_)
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
    const ReadView<R>& view_;
    const R& registry_;
    Handle handle_ = 0;
    Handle max_handle_ = 0;

public:
    ReadIterator(const ReadView<R>& view, bool at_start)
        : view_(view)
        , registry_(view.registry())
        , max_handle_(view.max_handle())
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
            .element = view_.get(handle_)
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

} // crucible::core::detail

} // crucible::core

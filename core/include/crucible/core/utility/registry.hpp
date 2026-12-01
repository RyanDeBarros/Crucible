#pragma once

#include <array>
#include <memory>
#include <optional>
#include <stdexcept>
#include <mutex>
#include <vector>

namespace crucible::core
{

template<typename Element, typename Handle = size_t>
class Registry
{
public:
    // TODO pass R to all inner classes via CRTP on Registry level (or even Mut/Immut?)
    // TODO these should not be inner classes, to allow for specialization instead of inheritance

    template<typename R, typename Mut>
    class WriteRange;

    template<typename R, typename Immut>
    class ReadRange;

    template<typename R, typename Mut, typename Immut>
    class WriteLock;

    template<typename R, typename Immut>
    class ReadLock;

    template<typename R, typename Mut, typename Immut>
    class WriteView;

    template<typename R, typename Immut>
    class ReadView;

    template<typename R, typename Mut, typename Immut>
    class WriteView
    {
        friend class WriteLock<R, Mut, Immut>;
        friend class ReadView<R, Immut>;

    protected:
        R& registry_;

        WriteView(R& registry)
            : registry_(registry)
        {
        }

    public:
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

        WriteRange<R, Mut> write_range() const
        {
            return WriteRange<R, Mut>(static_cast<const Mut&>(*this));
        }

        ReadRange<R, Immut> read_range() const
        {
            return Immut(*this).range();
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
    };

    template<typename R, typename Immut>
    class ReadView
    {
        friend class ReadLock<R, Immut>;

    protected:
        const R& registry_;

        ReadView(const R& registry)
            : registry_(registry)
        {
        }

    public:
        template<typename Mut>
        ReadView(const Mut& v) // TODO must be WriteView
            : registry_(v.registry_)
        {
        }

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
        
        ReadRange<R, Immut> range() const
        {
            return ReadRange<R, Immut>(static_cast<const Immut&>(*this));
        }

        size_t size() const
        {
            return registry_.size_unsafe();
        }

        Handle peek_next_handle() const
        {
            return registry_.peek_next_handle_unsafe();
        }
    };

    template<typename R, typename Mut, typename Immut>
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

        Mut operator()()
        {
            return mut();
        }

        Immut operator()() const
        {
            return immut();
        }

        Mut mut() const
        {
            if (registry_ == nullptr)
                throw std::runtime_error("Null pointer");

            if (!lock_.owns_lock())
                throw std::runtime_error("WriteLock does not own the mutex");

            return Mut(*registry_);
        }

        Immut immut() const
        {
            return Immut(mut());
        }
    };

    template<typename R, typename Immut>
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

        Immut operator()() const
        {
            return immut();
        }

        Immut immut() const
        {
            if (registry_ == nullptr)
                throw std::runtime_error("Null pointer");

            if (!lock_.owns_lock())
                throw std::runtime_error("ReadLock does not own the mutex");

            return Immut(*registry_);
        }
    };

    template<typename R, typename Mut>
    class WriteIterator
    {
    public:
        struct Entry
        {
            Handle handle;
            Element& element;
        };

    private:
        const Mut& view_;
        R& registry_;
        Handle handle_ = 0;
        Handle max_handle_ = 0;

    public:
        WriteIterator(const Mut& view, bool at_start)
            : view_(view)
            , registry_(view.registry())
        {
            max_handle_ = static_cast<Handle>(
                (registry_.pages_.size() - 1) * Page::kSize + registry_.pages_.back()->filled); // TODO registry_.max_handle(lock_)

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

    template<typename R, typename Immut>
    class ReadIterator
    {
    public:
        struct Entry
        {
            Handle handle;
            const Element& element;
        };

    private:
        const Immut& view_;
        const R& registry_;
        Handle handle_ = 0;
        Handle max_handle_ = 0;

    public:
        ReadIterator(const Immut& view, bool at_start)
            : view_(view)
            , registry_(view.registry())
        {
            max_handle_ = static_cast<Handle>(
                (registry_.pages_.size() - 1) * Page::kSize + registry_.pages_.back()->filled); // TODO registry_.max_handle(lock_)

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

    template<typename R, typename Mut>
    class WriteRange
    {
        template<typename R, typename Mut, typename Immut>
        friend class WriteView;

        const Mut& view_;

    private:
        WriteRange(const Mut& view)
            : view_(view)
        {
        }

    public:
        WriteIterator<R, Mut> begin() const
        {
            return WriteIterator<R, Mut>(view_, true);
        }

        WriteIterator<R, Mut> end() const
        {
            return WriteIterator<R, Mut>(view_, false);
        }
    };

    template<typename R, typename Immut>
    class ReadRange
    {
        friend class ReadView<R, Immut>;

        const Immut& view_;

    private:
        ReadRange(const Immut& view)
            : view_(view)
        {
        }

    public:
        ReadIterator<R, Immut> begin() const
        {
            return ReadIterator<R, Immut>(view_, true);
        }

        ReadIterator<R, Immut> end() const
        {
            return ReadIterator<R, Immut>(view_, false);
        }
    };

private:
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

    template<typename R, typename Mut, typename Immut>
    friend class WriteView;

    template<typename R, typename Immut>
    friend class ReadView;

protected:
    mutable std::mutex mutex_; // TODO use shared_mutex and allow multiple simultaneous ReadLocks

private:
    std::vector<std::unique_ptr<Page>> pages_;
    Handle free_head_ = 0;
    size_t count_ = 0;

public:
    Registry()
    {
        pages_.emplace_back(std::make_unique<Page>());
    }

protected:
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

private:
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

} // crucible::core

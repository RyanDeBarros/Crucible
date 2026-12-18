#include <crucible/core/util/registry.hpp>

namespace crucible::core
{

void SmartMutex::lock()
{
    acquire_writer();
}

bool SmartMutex::try_lock()
{
    return try_acquire_writer();
}

void SmartMutex::unlock() noexcept
{
    release_writer();
}

void SmartMutex::lock_shared()
{
    acquire_reader();
}

bool SmartMutex::try_lock_shared()
{
    return try_acquire_reader();
}

void SmartMutex::unlock_shared() noexcept
{
    release_reader();
}

void SmartMutex::acquire_writer()
{
    const auto id = std::this_thread::get_id();
    std::unique_lock guard(mutex_);

    auto it = thread_states_.find(id);
    if (it != thread_states_.end() && it->second.write_count != 0)
    {
        ++it->second.write_count;
        return;
    }

    waiting_writers_.push_back(id);

    const bool upgrading = it != thread_states_.end() && it->second.read_count != 0;

    if (upgrading)
        --active_readers_;

    try
    {
        condition_.wait(guard, [this, id] {
            return writer_ == std::thread::id{}
                && active_readers_ == 0
                && !waiting_writers_.empty()
                && waiting_writers_.front() == id;
        });
    }
    catch (...)
    {
        auto queued = std::find(waiting_writers_.begin(), waiting_writers_.end(), id);
        if (queued != waiting_writers_.end())
            waiting_writers_.erase(queued);

        if (upgrading)
            ++active_readers_;

        condition_.notify_all();
        throw;
    }

    waiting_writers_.pop_front();

    thread_states_[id].write_count = 1;
    writer_ = id;
}

bool SmartMutex::try_acquire_writer()
{
    const auto id = std::this_thread::get_id();
    std::lock_guard guard(mutex_);

    if (auto it = thread_states_.find(id); it != thread_states_.end())
    {
        if (it->second.write_count != 0)
        {
            ++it->second.write_count;
            return true;
        }

        if (it->second.read_count != 0)
        {
            if (writer_ != std::thread::id{}
                || active_readers_ != 1
                || !waiting_writers_.empty())
            {
                return false;
            }

            --active_readers_;
            it->second.write_count = 1;
            writer_ = id;
            return true;
        }
    }

    if (writer_ != std::thread::id{}
        || active_readers_ != 0
        || !waiting_writers_.empty())
    {
        return false;
    }

    thread_states_[id].write_count = 1;
    writer_ = id;
    return true;
}

void SmartMutex::release_writer() noexcept
{
    const auto id = std::this_thread::get_id();
    std::lock_guard guard(mutex_);

    auto it = thread_states_.find(id);

    if (it == thread_states_.end()
        || it->second.write_count == 0
        || writer_ != id)
    {
        std::terminate();
    }

    if (--it->second.write_count == 0)
    {
        writer_ = {};

        if (it->second.read_count != 0)
            ++active_readers_;
        else
            thread_states_.erase(it);

        condition_.notify_all();
    }
}

void SmartMutex::acquire_reader()
{
    const auto id = std::this_thread::get_id();
    std::unique_lock guard(mutex_);

    if (auto it = thread_states_.find(id); it != thread_states_.end())
    {
        ++it->second.read_count;
        return;
    }

    condition_.wait(guard, [this] { return writer_ == std::thread::id{} && waiting_writers_.empty(); });

    thread_states_[id].read_count = 1;
    ++active_readers_;
}

bool SmartMutex::try_acquire_reader()
{
    const auto id = std::this_thread::get_id();
    std::lock_guard guard(mutex_);

    if (auto it = thread_states_.find(id);
        it != thread_states_.end())
    {
        ++it->second.read_count;
        return true;
    }

    if (writer_ != std::thread::id{} || !waiting_writers_.empty())
        return false;

    thread_states_[id].read_count = 1;
    ++active_readers_;
    return true;
}

void SmartMutex::release_reader() noexcept
{
    const auto id = std::this_thread::get_id();
    std::lock_guard guard(mutex_);

    auto it = thread_states_.find(id);

    if (it == thread_states_.end() || it->second.read_count == 0)
        std::terminate();

    if (--it->second.read_count == 0 && it->second.write_count == 0)
    {
        --active_readers_;
        thread_states_.erase(it);
        condition_.notify_all();
    }
}

} // crucible::core

#pragma once

#include <deque>
#include <mutex>
#include <unordered_map>

namespace crucible::core
{

class SmartMutex
{
    struct ThreadState
    {
        size_t read_count = 0;
        size_t write_count = 0;
    };

    std::mutex mutex_;
    std::condition_variable condition_;
    std::unordered_map<std::thread::id, ThreadState> thread_states_;
    std::thread::id writer_{};
    size_t active_readers_ = 0;
    std::deque<std::thread::id> waiting_writers_;

public:
    SmartMutex() = default;
    SmartMutex(const SmartMutex&) = delete;
    SmartMutex(SmartMutex&&) = delete;

    void lock();
    bool try_lock();
    void unlock() noexcept;
    void lock_shared();
    bool try_lock_shared();
    void unlock_shared() noexcept;

private:
    void acquire_writer();
    bool try_acquire_writer();
    void release_writer() noexcept;
    void acquire_reader();
    bool try_acquire_reader();
    void release_reader() noexcept;
};

} // crucible::core

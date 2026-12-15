#pragma once

#include <optional>

namespace crucible::core
{

template<typename T, typename Callback>
class BufferedModif
{
    T* ref_;
    std::optional<Callback> callback_;

public:
    BufferedModif(T& ref, Callback callback)
        : ref_(&ref)
        , callback_(std::move(callback))
    {
    }

    BufferedModif(const BufferedModif&) = delete;
    BufferedModif(BufferedModif&&) noexcept = default;

    ~BufferedModif()
    {
        trigger();
    }

    BufferedModif& operator=(const BufferedModif&) = delete;
    BufferedModif& operator=(BufferedModif &&) noexcept = default;

    T& operator*()
    {
        return *ref_;
    }

    const T& operator*() const
    {
        return *ref_;
    }

    T* operator->()
    {
        return ref_;
    }

    const T* operator->() const
    {
        return ref_;
    }

    void trigger()
    {
        if (callback_)
            (*callback_)(*ref_);
    }
};

} // crucible::core

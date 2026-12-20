#pragma once

#include <array>

namespace crucible
{

struct Hasher
{
    size_t h = 0;

    constexpr operator size_t() const
    {
        return h;
    }

    static constexpr void hash_combine(size_t& hash, size_t with)
    {
        hash ^= with + 0x9e3779b97f4a7c15ULL + (hash << 6) + (hash >> 2);
    }

    constexpr Hasher& combine(size_t with)
    {
        hash_combine(h, with);
        return *this;
    }

    template<typename ty>
    constexpr Hasher& with(const ty& obj)
    {
        return combine(std::hash<ty>{}(obj));
    }

    template<typename hash, typename ty>
    constexpr Hasher& with_hash(const ty& obj)
    {
        return combine(hash{}(obj));
    }
};

template<typename hash = void>
struct stl_hash
{
    template<typename ty, size_t n>
    size_t operator()(const std::array<ty, n>& a) const noexcept
    {
        Hasher h;

        for (size_t i = 0; i < n; ++i)
            h.with_hash<hash>(a[i]);

        return h;
    }

    template<typename ty>
    constexpr size_t operator()(const std::pair<ty, ty>& p) const noexcept
    {
        return Hasher().with_hash<hash>(p.first).with_hash<hash>(p.second);
    }
};

template<>
struct stl_hash<void>
{
    template<typename ty, size_t n>
    size_t operator()(const std::array<ty, n>& a) const noexcept
    {
        Hasher h;

        for (size_t i = 0; i < n; ++i)
            h.with(a[i]);

        return h;
    }

    template<typename ty>
    constexpr size_t operator()(const std::pair<ty, ty>& p) const noexcept
    {
        return Hasher().with(p.first).with(p.second);
    }
};

} // namespace crucible

#pragma once

#include <crucible/core/typing/simplex.hpp>

#include <array>
#include <memory>
#include <string>

namespace crucible::core::typing
{

namespace detail
{

using TypeNodeId = size_t;

} // detail

class Type
{
    detail::TypeNodeId id_ = 0;

    Type(detail::TypeNodeId id);

public:
    Type(const Type&);
    Type(Type&&) noexcept;
    ~Type();

    Type& operator=(const Type&);
    Type& operator=(Type&&) noexcept;

    bool operator==(const Type&) const;
    bool valid() const;

    Simplex simplex() const;
    Type underlying(size_t idx) const;

    bool has_type_descendant(const Type& descendant) const;

    size_t hash() const;

    static Type make_bool();
    static Type make_int();
    static Type make_float();
    static Type make_string();
    static Type make_pointer(const Type& underlying_type);
    static Type make_enum(UserInstance user);
    static Type make_list(const Type& elem_type);
    static Type make_set(const Type& elem_type);
    static Type make_map(const Type& key_type, const Type& value_type);
    static Type make_struct(UserInstance user);
    static Type make_joker();

    static Type make_generic(Simplex simplex, const Type* args, size_t argcount);
    static Type make_generic(Simplex simplex, const Type* arg1, const Type* arg2);
};

} // crucible::core::typing

template<>
struct std::hash<crucible::core::typing::Type>
{
    size_t operator()(const crucible::core::typing::Type&) const;
};

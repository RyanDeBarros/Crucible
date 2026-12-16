#pragma once

#include <stdint.h>

namespace crucible::core::typing
{

enum class Kind
{
    None,

    Bool,
    Int,
    Float,
    String,
    Pointer,
    Enum,

    List,
    Set,
    Map,
    Struct,

    Joker
};

using UserInstance = uint32_t;

struct Simplex
{
    Kind kind;
    UserInstance user = 0;

    bool operator==(const Simplex&) const = default;

    size_t argcount() const;
};

} // crucible::core::typing

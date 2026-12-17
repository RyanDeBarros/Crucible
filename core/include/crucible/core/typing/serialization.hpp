#pragma once

#include <crucible/core/util/serialization.hpp>

namespace crucible::core
{

namespace typing
{

class Type;

} // typing

template<>
struct Serializer<typing::Type>
{
    toml::table serialize(const typing::Type& type) const;
    typing::Type deserialize(const toml::node_view<const toml::node> node) const;
};


} // crucible::core

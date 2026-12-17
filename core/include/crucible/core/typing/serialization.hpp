#pragma once

#include <toml++/toml.hpp>

namespace crucible::core::typing
{

class Type;

template<typename T>
class Serializer;

template<>
class Serializer<Type>
{
    toml::table serialize(const Type& type) const;
    Type deserialize(const toml::node_view<const toml::node> node) const;
};


} // crucible::core::typing

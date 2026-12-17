#pragma once

#include <toml++/toml.hpp>

namespace crucible::core::typing
{

class Type;

template<typename T>
struct Serializer; // TODO move to util/

template<>
struct Serializer<Type>
{
    toml::table serialize(const Type& type) const;
    Type deserialize(const toml::node_view<const toml::node> node) const;
};


} // crucible::core::typing

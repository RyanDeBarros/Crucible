#pragma once

#include <toml++/toml.hpp>

namespace crucible::core
{

template<typename T>
struct Serializer;
/*
 * toml::table serialize(const T& obj) const;
 * T deserialize(const toml::node_view<const toml::node> node) const;
 */


} // crucible::core

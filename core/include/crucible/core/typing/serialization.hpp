#pragma once

#include <toml++/toml.hpp>

namespace crucible::core::typing
{

// TODO move to core error class
class SerializeError
    : public std::runtime_error
{
public:
    explicit SerializeError(const std::string& message)
        : std::runtime_error(message)
    {
    }
};

class SerializeErrorBuilder
{
    std::stringstream stream_;

public:
    template<typename T>
    SerializeErrorBuilder& operator<<(T&& value)
    {
        stream_ << std::forward<T>(value);
        return *this;
    }

    operator SerializeError() const;
};

#define THROW_SERIALIZE_ERROR(message) throw std::move(SerializeErrorBuilder() << message);

class Type;

template<typename T>
class Serializer;

template<>
class Serializer<Type>
{
    toml::table serialize(const Type& type) const;
    Type deserialize(const toml::node_view<const toml::table> table) const;
};


} // crucible::core::typing

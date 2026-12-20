#pragma once

#include <crucible/core/typing/type.hpp>

#include <external/reflector.hpp>

namespace crucible::core::typing
{

enum class StorageState
{
    Uninitialized,
    Initialized,
    Null
};

class Storage
{
    Type type_;
    reflector::box payload_;
    StorageState state_;

    Storage(Type type, reflector::box payload, StorageState state);

public:
    const Type& type() const;
    const reflector::box& payload() const;
    StorageState state() const;

    const reflector::box* get(const Type& type) const;
    reflector::box* get(const Type& type);
    bool set(Storage other);
    
    bool operator==(const Storage&) const = default;
    size_t hash() const;

    static Storage make_uninitialized(Type type);
    static Storage make_initialized(Type type, reflector::box payload);
    static Storage make_null(Type type);

    static bool is_valid_payload(const Type& type, const reflector::box& payload);
};

} // crucible::core::typing

template<>
struct std::hash<crucible::core::typing::Storage>
{
    size_t operator()(const crucible::core::typing::Storage&) const;
};

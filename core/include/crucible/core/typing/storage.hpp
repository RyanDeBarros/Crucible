#pragma once

#include <crucible/core/modules/module_id.hpp>

#include <crucible/core/typing/type.hpp>

#include <external/reflector.hpp>

#include <unordered_map>
#include <unordered_set>
#include <vector>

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

// TODO move payloads to different file

struct BoolPayload
{
    bool value;

    bool operator==(const BoolPayload&) const = default;
};

struct IntPayload
{
    int64_t value;

    bool operator==(const IntPayload&) const = default;
};

struct FloatPayload
{
    double value;

    bool operator==(const FloatPayload&) const = default;
};

struct StringPayload
{
    std::string value;

    bool operator==(const StringPayload&) const = default;
};

struct PointerPayload
{
    modules::ModuleId value;

    bool operator==(const PointerPayload&) const = default;
};

struct EnumPayload
{
    uint64_t value;

    bool operator==(const EnumPayload&) const = default;
};

struct ListPayload
{
    reflector::box value;

    ListPayload() = default;

    template<typename T> // must be payload
    ListPayload(std::vector<T> value)
        : value(reflector::forward_to_box(std::move(value)))
    {
    }

    bool operator==(const ListPayload&) const = default;
};

struct SetPayload
{
    reflector::box value;

    SetPayload() = default;

    template<typename T> // must be payload
    SetPayload(std::unordered_set<T> value)
        : value(reflector::forward_to_box(std::move(value)))
    {
    }

    bool operator==(const SetPayload&) const = default;
};

struct MapPayload
{
    reflector::box value;

    MapPayload() = default;

    template<typename K, typename V> // must be payloads
    MapPayload(std::unordered_map<K, V> value)
        : value(reflector::forward_to_box(std::move(value)))
    {
    }

    bool operator==(const MapPayload&) const = default;
};

struct StructPayload
{
    std::vector<reflector::box> value; // must contain payloads

    bool operator==(const StructPayload&) const = default;
};

struct JokerPayload
{
    Storage value;

    bool operator==(const JokerPayload&) const = default;
};

struct NullPayload
{
};

} // crucible::core::typing

template<>
struct std::hash<crucible::core::typing::Storage>
{
    size_t operator()(const crucible::core::typing::Storage&) const;
};

template<>
struct std::hash<crucible::core::typing::BoolPayload>
{
    size_t operator()(const crucible::core::typing::BoolPayload&) const;
};

template<>
struct std::hash<crucible::core::typing::IntPayload>
{
    size_t operator()(const crucible::core::typing::IntPayload&) const;
};

template<>
struct std::hash<crucible::core::typing::FloatPayload>
{
    size_t operator()(const crucible::core::typing::FloatPayload&) const;
};

template<>
struct std::hash<crucible::core::typing::StringPayload>
{
    size_t operator()(const crucible::core::typing::StringPayload&) const;
};

template<>
struct std::hash<crucible::core::typing::PointerPayload>
{
    size_t operator()(const crucible::core::typing::PointerPayload&) const;
};

template<>
struct std::hash<crucible::core::typing::EnumPayload>
{
    size_t operator()(const crucible::core::typing::EnumPayload&) const;
};

template<>
struct std::hash<crucible::core::typing::ListPayload>
{
    size_t operator()(const crucible::core::typing::ListPayload&) const;
};

template<>
struct std::hash<crucible::core::typing::SetPayload>
{
    size_t operator()(const crucible::core::typing::SetPayload&) const;
};

template<>
struct std::hash<crucible::core::typing::MapPayload>
{
    size_t operator()(const crucible::core::typing::MapPayload&) const;
};

template<>
struct std::hash<crucible::core::typing::StructPayload>
{
    size_t operator()(const crucible::core::typing::StructPayload&) const;
};

template<>
struct std::hash<crucible::core::typing::JokerPayload>
{
    size_t operator()(const crucible::core::typing::JokerPayload&) const;
};

#define CRUCIBLE_CORE_TYPING_PAYLOAD_SWITCH(kind, M) \
    switch (kind) \
    { \
    case crucible::core::typing::Kind::Bool: { M(crucible::core::typing::BoolPayload); break; } \
    case crucible::core::typing::Kind::Int: { M(crucible::core::typing::IntPayload); break; } \
    case crucible::core::typing::Kind::Float: { M(crucible::core::typing::FloatPayload); break; } \
    case crucible::core::typing::Kind::String: { M(crucible::core::typing::StringPayload); break; } \
    case crucible::core::typing::Kind::Pointer: { M(crucible::core::typing::PointerPayload); break; } \
    case crucible::core::typing::Kind::Enum: { M(crucible::core::typing::EnumPayload); break; } \
    case crucible::core::typing::Kind::List: { M(crucible::core::typing::ListPayload); break; } \
    case crucible::core::typing::Kind::Set: { M(crucible::core::typing::SetPayload); break; } \
    case crucible::core::typing::Kind::Map: { M(crucible::core::typing::MapPayload); break; } \
    case crucible::core::typing::Kind::Struct: { M(crucible::core::typing::StructPayload); break; } \
    case crucible::core::typing::Kind::Joker: { M(crucible::core::typing::JokerPayload); break; } \
    }

#define _CRUCIBLE_CORE_TYPING_PAYLOAD_SWITCH_INNER(kind2, M, P1) \
    switch (kind2) \
    { \
    case crucible::core::typing::Kind::Bool: { M(P1, crucible::core::typing::BoolPayload); break; } \
    case crucible::core::typing::Kind::Int: { M(P1, crucible::core::typing::IntPayload); break; } \
    case crucible::core::typing::Kind::Float: { M(P1, crucible::core::typing::FloatPayload); break; } \
    case crucible::core::typing::Kind::String: { M(P1, crucible::core::typing::StringPayload); break; } \
    case crucible::core::typing::Kind::Pointer: { M(P1, crucible::core::typing::PointerPayload); break; } \
    case crucible::core::typing::Kind::Enum: { M(P1, crucible::core::typing::EnumPayload); break; } \
    case crucible::core::typing::Kind::List: { M(P1, crucible::core::typing::ListPayload); break; } \
    case crucible::core::typing::Kind::Set: { M(P1, crucible::core::typing::SetPayload); break; } \
    case crucible::core::typing::Kind::Map: { M(P1, crucible::core::typing::MapPayload); break; } \
    case crucible::core::typing::Kind::Struct: { M(P1, crucible::core::typing::StructPayload); break; } \
    case crucible::core::typing::Kind::Joker: { M(P1, crucible::core::typing::JokerPayload); break; } \
    }

#define CRUCIBLE_CORE_TYPING_PAYLOAD_SWITCH_2(kind1, kind2, M) \
    switch (kind1) \
    { \
    case crucible::core::typing::Kind::Bool: { _CRUCIBLE_CORE_TYPING_PAYLOAD_SWITCH_INNER(kind2, M, crucible::core::typing::BoolPayload); break; } \
    case crucible::core::typing::Kind::Int: { _CRUCIBLE_CORE_TYPING_PAYLOAD_SWITCH_INNER(kind2, M, crucible::core::typing::IntPayload); break; } \
    case crucible::core::typing::Kind::Float: { _CRUCIBLE_CORE_TYPING_PAYLOAD_SWITCH_INNER(kind2, M, crucible::core::typing::FloatPayload); break; } \
    case crucible::core::typing::Kind::String: { _CRUCIBLE_CORE_TYPING_PAYLOAD_SWITCH_INNER(kind2, M, crucible::core::typing::StringPayload); break; } \
    case crucible::core::typing::Kind::Pointer: { _CRUCIBLE_CORE_TYPING_PAYLOAD_SWITCH_INNER(kind2, M, crucible::core::typing::PointerPayload); break; } \
    case crucible::core::typing::Kind::Enum: { _CRUCIBLE_CORE_TYPING_PAYLOAD_SWITCH_INNER(kind2, M, crucible::core::typing::EnumPayload); break; } \
    case crucible::core::typing::Kind::List: { _CRUCIBLE_CORE_TYPING_PAYLOAD_SWITCH_INNER(kind2, M, crucible::core::typing::ListPayload); break; } \
    case crucible::core::typing::Kind::Set: { _CRUCIBLE_CORE_TYPING_PAYLOAD_SWITCH_INNER(kind2, M, crucible::core::typing::SetPayload); break; } \
    case crucible::core::typing::Kind::Map: { _CRUCIBLE_CORE_TYPING_PAYLOAD_SWITCH_INNER(kind2, M, crucible::core::typing::MapPayload); break; } \
    case crucible::core::typing::Kind::Struct: { _CRUCIBLE_CORE_TYPING_PAYLOAD_SWITCH_INNER(kind2, M, crucible::core::typing::StructPayload); break; } \
    case crucible::core::typing::Kind::Joker: { _CRUCIBLE_CORE_TYPING_PAYLOAD_SWITCH_INNER(kind2, M, crucible::core::typing::JokerPayload); break; } \
    }

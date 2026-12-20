#include <crucible/core/typing/payloads.hpp>

size_t std::hash<crucible::core::typing::BoolPayload>::operator()(
    const crucible::core::typing::BoolPayload& pld) const
{
    return std::hash<bool>{}(pld.value);
}

size_t std::hash<crucible::core::typing::IntPayload>::operator()(
    const crucible::core::typing::IntPayload& pld) const
{
    return std::hash<int64_t>{}(pld.value);
}

size_t std::hash<crucible::core::typing::FloatPayload>::operator()(
    const crucible::core::typing::FloatPayload& pld) const
{
    return std::hash<double>{}(pld.value);
}

size_t std::hash<crucible::core::typing::StringPayload>::operator()(
    const crucible::core::typing::StringPayload& pld) const
{
    return std::hash<std::string>{}(pld.value);
}

size_t std::hash<crucible::core::typing::PointerPayload>::operator()(
    const crucible::core::typing::PointerPayload& pld) const
{
    return std::hash<crucible::core::modules::ModuleId>{}(pld.value);
}

size_t std::hash<crucible::core::typing::EnumPayload>::operator()(
    const crucible::core::typing::EnumPayload& pld) const
{
    return std::hash<uint64_t>{}(pld.value);
}

size_t std::hash<crucible::core::typing::ListPayload>::operator()(
    const crucible::core::typing::ListPayload& pld) const
{
    return std::hash<reflector::box>{}(pld.value);
}

size_t std::hash<crucible::core::typing::SetPayload>::operator()(
    const crucible::core::typing::SetPayload& pld) const
{
    return std::hash<reflector::box>{}(pld.value);
}

size_t std::hash<crucible::core::typing::MapPayload>::operator()(
    const crucible::core::typing::MapPayload& pld) const
{
    return std::hash<reflector::box>{}(pld.value);
}

size_t std::hash<crucible::core::typing::StructPayload>::operator()(
    const crucible::core::typing::StructPayload& pld) const
{
    size_t h = 0;
    for (const auto& field : pld.value)
        h ^= std::hash<reflector::box>{}(field)+0x9e3779b9 + (h << 6) + (h >> 2);
    return h;
}

size_t std::hash<crucible::core::typing::JokerPayload>::operator()(
    const crucible::core::typing::JokerPayload& pld) const
{
    return std::hash<crucible::core::typing::Storage>{}(pld.value);
}

#include <crucible/core/typing/user_registries.hpp>

#include <crucible/core/typing/type.hpp>

#include <unordered_set>

namespace crucible::core::typing
{

EnumRegistry gEnumRegistry{};
StructRegistry gStructRegistry{};

EnumRegistry::WriteLock EnumRegistry::write()
{
    return WriteLock(*this);
}

EnumRegistry::ReadLock EnumRegistry::read() const
{
    return ReadLock(*this);
}

bool StructTemplate::valid() const
{
    std::unordered_set<std::string> names;
    for (const auto& [name, type] : fields)
    {
        if (!names.insert(name).second)
            return false;
    }

    return true;
}

void StructTemplate::assert_valid() const
{
    if (!valid())
        throw std::logic_error("Struct template has duplicate field names");
}

StructRegistry::WriteLock StructRegistry::write()
{
    return WriteLock(*this);
}

StructRegistry::ReadLock StructRegistry::read() const
{
    return ReadLock(*this);
}

} // namespace crucible::core::typing

namespace crucible::core
{

using namespace typing;

std::string WriteView<EnumRegistry>::enum_title(UserInstance user) const
{
    return get(user).title;
}

std::string WriteView<EnumRegistry>::enum_name(UserInstance user, uint64_t index) const
{
    const auto& names = get(user).names;
    if (index >= names.size())
        throw std::out_of_range("Enum name index out of range");

    return names[index];
}

uint64_t WriteView<EnumRegistry>::enum_count(UserInstance user) const
{
    return get(user).names.size();
}

std::string ReadView<EnumRegistry>::enum_title(UserInstance user) const
{
    return get(user).title;
}

std::string ReadView<EnumRegistry>::enum_name(UserInstance user, uint64_t index) const
{
    const auto& names = get(user).names;
    if (index >= names.size())
        throw std::out_of_range("Enum name index out of range");

    return names[index];
}

uint64_t ReadView<EnumRegistry>::enum_count(UserInstance user) const
{
    return get(user).names.size();
}

UserInstance WriteView<StructRegistry>::add(StructTemplate tmpl)
{
    tmpl.assert_valid();
    return WriteViewBase<StructRegistry>::add(std::move(tmpl));
}

std::string WriteView<StructRegistry>::struct_title(UserInstance user) const
{
    return get(user).title;
}

size_t WriteView<StructRegistry>::struct_field_count(UserInstance user) const
{
    return get(user).fields.size();
}

std::string WriteView<StructRegistry>::struct_field_name(UserInstance user, uint64_t index) const
{
    const auto& fields = get(user).fields;
    if (index >= fields.size())
        throw std::out_of_range("Struct field index out of range");

    return fields[index].first;
}

Type WriteView<StructRegistry>::struct_field_type(UserInstance user, uint64_t index) const
{
    const auto& fields = get(user).fields;
    if (index >= fields.size())
        throw std::out_of_range("Struct field index out of range");

    return fields[index].second;
}

Type WriteView<StructRegistry>::struct_field_type(UserInstance user, const std::string_view name) const
{
    const auto& fields = get(user).fields;
    for (const auto& [fname, ftype] : fields)
    {
        if (fname == name)
            return ftype;
    }

    throw std::logic_error("Struct field does not exist");
}

std::string ReadView<StructRegistry>::struct_title(UserInstance user) const
{
    return get(user).title;
}

size_t ReadView<StructRegistry>::struct_field_count(UserInstance user) const
{
    return get(user).fields.size();
}

std::string ReadView<StructRegistry>::struct_field_name(UserInstance user, uint64_t index) const
{
    const auto& fields = get(user).fields;
    if (index >= fields.size())
        throw std::out_of_range("Struct field index out of range");

    return fields[index].first;
}

Type ReadView<StructRegistry>::struct_field_type(UserInstance user, uint64_t index) const
{
    const auto& fields = get(user).fields;
    if (index >= fields.size())
        throw std::out_of_range("Struct field index out of range");

    return fields[index].second;
}

Type ReadView<StructRegistry>::struct_field_type(UserInstance user, const std::string_view name) const
{
    const auto& fields = get(user).fields;
    for (const auto& [fname, ftype] : fields)
    {
        if (fname == name)
            return ftype;
    }

    throw std::logic_error("Struct field does not exist");
}

} // crucible::core

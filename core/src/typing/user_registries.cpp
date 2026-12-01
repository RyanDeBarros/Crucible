#include <crucible/core/typing/user_registries.hpp>

#include <crucible/core/typing/type.hpp>

#include <unordered_set>

namespace crucible::core::typing
{

EnumRegistry gEnumRegistry{};
StructRegistry gStructRegistry{};

std::string EnumRegistry::WriteView::enum_title(UserInstance user) const
{
    return get(user).title;
}

std::string EnumRegistry::WriteView::enum_name(UserInstance user, uint64_t index) const
{
    const auto& names = get(user).names;
    if (index >= names.size())
        throw std::out_of_range("Enum name index out of range");

    return names[index];
}

uint64_t EnumRegistry::WriteView::enum_count(UserInstance user) const
{
    return get(user).names.size();
}

std::string EnumRegistry::ReadView::enum_title(UserInstance user) const
{
    return get(user).title;
}

std::string EnumRegistry::ReadView::enum_name(UserInstance user, uint64_t index) const
{
    const auto& names = get(user).names;
    if (index >= names.size())
        throw std::out_of_range("Enum name index out of range");

    return names[index];
}

uint64_t EnumRegistry::ReadView::enum_count(UserInstance user) const
{
    return get(user).names.size();
}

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

UserInstance StructRegistry::WriteView::add(StructTemplate tmpl)
{
    tmpl.assert_valid();
    return SuperView::add(std::move(tmpl));
}

std::string StructRegistry::WriteView::struct_title(UserInstance user) const
{
    return get(user).title;
}

size_t StructRegistry::WriteView::struct_field_count(UserInstance user) const
{
    return get(user).fields.size();
}

std::string StructRegistry::WriteView::struct_field_name(UserInstance user, uint64_t index) const
{
    const auto& fields = get(user).fields;
    if (index >= fields.size())
        throw std::out_of_range("Struct field index out of range");

    return fields[index].first;
}

Type StructRegistry::WriteView::struct_field_type(UserInstance user, uint64_t index) const
{
    const auto& fields = get(user).fields;
    if (index >= fields.size())
        throw std::out_of_range("Struct field index out of range");

    return fields[index].second;
}

Type StructRegistry::WriteView::struct_field_type(UserInstance user, const std::string_view name) const
{
    const auto& fields = get(user).fields;
    for (const auto& [fname, ftype] : fields)
    {
        if (fname == name)
            return ftype;
    }

    throw std::logic_error("Struct field does not exist");
}

std::string StructRegistry::ReadView::struct_title(UserInstance user) const
{
    return get(user).title;
}

size_t StructRegistry::ReadView::struct_field_count(UserInstance user) const
{
    return get(user).fields.size();
}

std::string StructRegistry::ReadView::struct_field_name(UserInstance user, uint64_t index) const
{
    const auto& fields = get(user).fields;
    if (index >= fields.size())
        throw std::out_of_range("Struct field index out of range");

    return fields[index].first;
}

Type StructRegistry::ReadView::struct_field_type(UserInstance user, uint64_t index) const
{
    const auto& fields = get(user).fields;
    if (index >= fields.size())
        throw std::out_of_range("Struct field index out of range");

    return fields[index].second;
}

Type StructRegistry::ReadView::struct_field_type(UserInstance user, const std::string_view name) const
{
    const auto& fields = get(user).fields;
    for (const auto& [fname, ftype] : fields)
    {
        if (fname == name)
            return ftype;
    }

    throw std::logic_error("Struct field does not exist");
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

#include <crucible/core/typing/struct_registry.hpp>

#include <crucible/core/typing/serialization.hpp>
#include <crucible/core/typing/type.hpp>

#include <unordered_set>

namespace crucible::core::typing
{

StructRegistry gStructRegistry{};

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

bool StructTemplate::recursive(const StructRegistry::ReadView view, UserInstance top_struct) const
{
    for (const auto& [name, type] : fields)
    {
        auto simplex = type.simplex();

        if (simplex.kind == Kind::Struct)
        {
            if (simplex.user == top_struct)
                return true;

            if (view.get(simplex.user).recursive(view, top_struct))
                return true;
        }
    }

    return false;
}

void StructTemplate::assert_valid() const
{
    if (!valid())
        throw std::logic_error("Struct template has duplicate field names");
}

} // namespace crucible::core::typing

namespace crucible::core::detail
{

using namespace typing;

namespace serial
{

struct StructEntry
{
    UserInstance user;
    std::string title;
    std::vector<std::pair<std::string, Type>> fields;
 };

static const char* const kStructArray = "struct";
static const char* const kUser = "user";
static const char* const kTitle = "title";
static const char* const kFields = "fields";
static const char* const kName = "name";
static const char* const kType = "type";

} // serial

UserInstance WriteView<StructRegistry>::add(StructTemplate tmpl)
{
    tmpl.assert_valid();
    return WriteViewBase<StructRegistry>::add(std::move(tmpl));
}

void WriteView<StructRegistry>::deserialize(std::istream& stream)
{
    // TODO 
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

void ReadView<StructRegistry>::serialize(std::ostream& stream) const
{
    toml::array struct_array;
    struct_array.reserve(size());

    for (const auto& [handle, entry] : range())
    {
        toml::table struct_entry;
        struct_entry.insert(serial::kUser, static_cast<int64_t>(handle));
        struct_entry.insert(serial::kTitle, entry.title);

        toml::array fields;
        fields.reserve(entry.fields.size());
        for (const auto& [name, type] : entry.fields)
        {
            toml::table field;
            field.insert(serial::kName, name);
            field.insert(serial::kType, Serializer<Type>{}.serialize(type));
            fields.push_back(std::move(field));
        }

        struct_entry.insert(serial::kFields, std::move(fields));
        struct_array.push_back(std::move(struct_entry));
    }

    toml::table main;
    main.insert(serial::kStructArray, std::move(struct_array));
    stream << main;
}

} // crucible::core::detail

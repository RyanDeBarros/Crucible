#include <crucible/core/typing/user_registries.hpp>

#include <crucible/core/logging/logger.hpp>

#include <crucible/core/typing/type.hpp>

#include <unordered_set>

#include <toml++/toml.hpp>

namespace crucible::core::typing
{

namespace serial
{

struct EnumEntry
{
    UserInstance user;
    std::string title;
    std::vector<std::string> values;
};

static const char* const enum_array = "enum";
static const char* const user = "user";
static const char* const title = "title";
static const char* const values = "values";

} // serial

EnumRegistry gEnumRegistry{};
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

void StructTemplate::assert_valid() const
{
    if (!valid())
        throw std::logic_error("Struct template has duplicate field names");
}

} // namespace crucible::core::typing

namespace crucible::core::detail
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

// TODO expose in ReadView instead
void WriteView<EnumRegistry>::serialize(std::ostream& stream)
{
    toml::array enum_array;
    enum_array.reserve(size());

    for (const auto& [handle, entry] : read_range())
    {
        toml::table enum_entry;
        enum_entry.insert(serial::user, static_cast<int64_t>(handle));
        enum_entry.insert(serial::title, entry.title);

        toml::array values;
        values.reserve(entry.names.size());
        for (const auto& name : entry.names)
            values.push_back(name);

        enum_entry.insert(serial::values, std::move(values));
    }

    toml::table main;
    main.insert(serial::enum_array, std::move(enum_array));
    stream << main;
}

void WriteView<EnumRegistry>::deserialize(std::istream& stream)
{
    toml::parse_result parsed;
    try
    {
        parsed = toml::parse(stream);
    }
    catch (const toml::parse_error& err)
    {
        LOG.error(kIO) << "Cannot deserialize enum registry: " << err.description();
        return;
    }
    catch (...)
    {
        LOG.error(kIO) << "Cannot deserialize enum registry: unknown error";
        return;
    }

    auto* array = parsed[serial::enum_array].as_array();
    if (!array)
    {
        LOG.warning(kIO) << "Enum registry serialization is missing \"" << serial::enum_array << "\" field";
        return;
    }

    std::unordered_map<UserInstance, size_t> user_counter;
    std::vector<serial::EnumEntry> entries;
    entries.reserve(array->size());

    bool failed = false;

    size_t idx = 0;
    array->for_each([&failed, &idx, &entries, &user_counter](const auto& entry) {
        if constexpr (toml::is_table<decltype(entry)>)
        {
            bool entry_failed = false;

            serial::EnumEntry enum_entry;

            if (auto user = entry[serial::user].value<int64_t>())
                enum_entry.user = *user;
            else
            {
                entry_failed = true;
                LOG.error(kIO) << "Cannot parse enum entry (" << idx << ")'s user instance";
            }

            if (auto title = entry[serial::title].value<std::string>())
                enum_entry.title = *title;
            else
            {
                entry_failed = true;
                LOG.error(kIO) << "Cannot parse enum entry (" << idx << ")'s title";
            }
            
            if (auto values_array = entry[serial::values].as_array())
            {
                enum_entry.values.reserve(values_array->size());
                for (size_t i = 0; i < values_array->size(); ++i)
                {
                    if (auto value = values_array->get(i)->value<std::string>())
                        enum_entry.values.push_back(*value);
                    else
                    {
                        entry_failed = true;
                        LOG.error(kIO) << "Cannot parse enum entry (" << idx << ")'s value at index " << i;
                    }
                }
            }

            if (!entry_failed)
            {
                ++user_counter[enum_entry.user];
                entries.push_back(std::move(enum_entry));
            }
            else
                failed = true;
        }
        else
        {
            failed = true;
            LOG.error(kIO) << "Cannot parse enum entry (" << idx << ")";
        }

        idx++;
    });

    for (auto [user, count] : user_counter)
    {
        if (count > 1)
        {
            failed = true;
            LOG.error(kIO) << "Enum registry serialization contains "
                << count << " duplicates of the user instance #" << user;
        }
        
        if (exists(user))
        {
            failed = true;
            LOG.error(kIO) << "Enum registry cannot deserialize user instance #"
                << user << " because it already exists in registry";
        }
    }

    if (failed)
        return;

    for (auto&& entry : entries)
    {
        if (!insert_raw(entry.user, Element{ .title = std::move(entry.title), .names = entry.values }))
        {
            failed = true;
            LOG.error(kIO) << "Enum registry unable to insert user instance #" << entry.user;
        }
    }

    rebuild();

    if (!failed)
        LOG.info(kIO) << "Enum registry deserialization successful";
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

} // crucible::core::detail

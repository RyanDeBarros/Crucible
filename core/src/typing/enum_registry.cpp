#include <crucible/core/typing/enum_registry.hpp>

#include <crucible/core/logging/logger.hpp>

#include <toml++/toml.hpp>

namespace crucible::core::typing
{

EnumRegistry gEnumRegistry{};

} // crucible::core::typing

namespace crucible::core::detail
{

using namespace typing;

namespace serial
{

struct EnumEntry
{
    UserInstance user;
    std::string title;
    std::vector<std::string> names;
};

static const char* const kEnumArray = "enum";
static const char* const kUser = "user";
static const char* const kTitle = "title";
static const char* const kNames = "names";

} // serial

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

    auto* array = parsed[serial::kEnumArray].as_array();
    if (!array)
    {
        LOG.warning(kIO) << "Enum registry serialization is missing \"" << serial::kEnumArray << "\" field";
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

            if (auto user = entry[serial::kUser].value<int64_t>())
                enum_entry.user = *user;
            else
            {
                entry_failed = true;
                LOG.error(kIO) << "Cannot parse enum entry (" << idx << ")'s user instance";
            }

            if (auto title = entry[serial::kTitle].value<std::string>())
                enum_entry.title = *title;
            else
            {
                entry_failed = true;
                LOG.error(kIO) << "Cannot parse enum entry (" << idx << ")'s title";
            }

            if (auto names_array = entry[serial::kNames].as_array())
            {
                enum_entry.names.reserve(names_array->size());
                for (size_t i = 0; i < names_array->size(); ++i)
                {
                    if (auto value = names_array->get(i)->value<std::string>())
                        enum_entry.names.push_back(*value);
                    else
                    {
                        entry_failed = true;
                        LOG.error(kIO) << "Cannot parse enum entry (" << idx << ")'s name at index " << i;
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

        if (read().exists(user))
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
        if (!insert_raw(entry.user, Element{ .title = std::move(entry.title), .names = entry.names }))
        {
            failed = true;
            LOG.error(kIO) << "Enum registry unable to insert user instance #" << entry.user;
        }
    }

    rebuild();

    if (!failed)
        LOG.debug(kIO) << "Enum registry deserialization successful";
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

void ReadView<EnumRegistry>::serialize(std::ostream& stream) const
{
    toml::array enum_array;
    enum_array.reserve(size());

    for (const auto& [handle, entry] : range())
    {
        toml::table enum_entry;
        enum_entry.insert(serial::kUser, static_cast<int64_t>(handle));
        enum_entry.insert(serial::kTitle, entry.title);

        toml::array names;
        names.reserve(entry.names.size());
        for (const auto& name : entry.names)
            names.push_back(name);

        enum_entry.insert(serial::kNames, std::move(names));
        enum_array.push_back(std::move(enum_entry));
    }

    toml::table main;
    main.insert(serial::kEnumArray, std::move(enum_array));
    stream << main;
}

} // crucible::core::detail

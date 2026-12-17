#include <crucible/core/typing/struct_registry.hpp>

#include <crucible/core/typing/serialization.hpp>
#include <crucible/core/typing/type.hpp>

#include <crucible/core/logging/logger.hpp>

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

struct LutValue
{
    size_t count = 0;
    size_t first_index = 0;
};

struct DeserializeContext
{
    std::vector<serial::StructEntry> entries;
    std::unordered_map<UserInstance, LutValue> user_lut;
};

static const char* const kStructArray = "struct";
static const char* const kUser = "user";
static const char* const kTitle = "title";
static const char* const kFields = "fields";
static const char* const kFieldName = "name";
static const char* const kType = "type";

static void recursive_paths(
    const DeserializeContext& ctx,
    UserInstance top_struct,
    const std::vector<std::pair<std::string, Type>>& fields,
    std::vector<std::vector<size_t>>& paths,
    size_t& num_paths)
{
    for (size_t i = 0; i < fields.size(); ++i)
    {
        const auto& field = fields[i].second;
        auto field_simplex = field.simplex();

        if (field_simplex.kind == core::typing::Kind::Struct)
        {
            if (field_simplex.user == top_struct)
            {
                paths.push_back({ i });
                ++num_paths;
                continue;
            }

            if (auto it = ctx.user_lut.find(field_simplex.user); it != ctx.user_lut.end())
            {
                const auto& field = ctx.entries[it->second.first_index];
                size_t written;
                recursive_paths(ctx, top_struct, field.fields, paths, written);
                num_paths += written;
                for (size_t j = 0; j < written; ++j)
                {
                    (paths.rbegin() + j)->push_back(i);
                    ++num_paths;
                }
            }
        }
    }
}

static std::vector<std::vector<size_t>> recursive_paths(
    const DeserializeContext& ctx,
    UserInstance top_struct,
    const std::vector<std::pair<std::string, Type>>& fields)
{
    std::vector<std::vector<size_t>> paths;
    size_t num_paths;
    recursive_paths(ctx, top_struct, fields, paths, num_paths);
    return paths;
}

static bool validate_recursion(const ReadView<StructRegistry> view, const DeserializeContext& ctx)
{
    bool failed = false;

    size_t idx = 0;
    for (const auto& entry : ctx.entries)
    {
        for (size_t i = 0; i < entry.fields.size(); ++i)
        {
            const auto& field_type = entry.fields[i].second;
            auto field_simplex = field_type.simplex();

            if (field_simplex.kind == core::typing::Kind::Struct)
            {
                if (field_simplex.user == entry.user)
                {
                    LOG.error(kIO) << "Struct registry deserialization: entry ("
                        << idx << ")'s field (" << i << ") is directly recursive";
                    failed = true;
                    continue;
                }

                if (auto it = ctx.user_lut.find(field_simplex.user); it != ctx.user_lut.end())
                {
                    const auto& field = ctx.entries[it->second.first_index];

                    for (const auto& path : serial::recursive_paths(ctx, entry.user, field.fields))
                    {
                        LogLine log = LOG.error(kIO) << "Struct registry deserialization: entry ("
                            << idx << ")'s field (" << i << ") has a recursive field at index path: ";

                        for (size_t j = 0; j < path.size(); ++j)
                        {
                            log << *(path.rbegin() + j);
                            if (j + 1 < path.size())
                                log << '.';
                        }

                        failed = true;
                    }
                }
                else if (!view.exists(field_simplex.user))
                {
                    LOG.error(kIO) << "Struct registry deserialization: entry (" << idx << ")'s field (" << i
                        << ")'s user instance is not present in registry or deserialized stream";
                    failed = true;
                }
            }
        }

        ++idx;
    }

    return failed;
}

} // serial

UserInstance WriteView<StructRegistry>::add(StructTemplate tmpl)
{
    tmpl.assert_valid();
    return WriteViewBase<StructRegistry>::add(std::move(tmpl));
}

void WriteView<StructRegistry>::deserialize(std::istream& stream)
{
    toml::parse_result parsed;
    try
    {
        parsed = toml::parse(stream);
    }
    catch (const toml::parse_error& err)
    {
        LOG.error(kIO) << "Cannot deserialize struct registry: " << err.description();
        return;
    }
    catch (...)
    {
        LOG.error(kIO) << "Cannot deserialize struct registry: unknown error";
        return;
    }

    auto* array = parsed[serial::kStructArray].as_array();
    if (!array)
    {
        LOG.warning(kIO) << "Cannot deserialize struct registry array";
        return;
    }

    struct LutValue
    {
        size_t count = 0;
        size_t first_index = 0;
    };

    serial::DeserializeContext ctx;
    ctx.entries.reserve(array->size());

    bool failed = false;

    size_t idx = 0;
    array->for_each([&failed, &idx, &ctx](const auto& entry) {
        if constexpr (toml::is_table<decltype(entry)>)
        {
            bool entry_failed = false;

            serial::StructEntry struct_entry;

            if (auto user = entry[serial::kUser].value<int64_t>())
                struct_entry.user = *user;
            else
            {
                entry_failed = true;
                LOG.error(kIO) << "Cannot deserialize struct entry (" << idx << ")'s user instance";
            }

            if (auto title = entry[serial::kTitle].value<std::string>())
                struct_entry.title = *title;
            else
            {
                entry_failed = true;
                LOG.error(kIO) << "Cannot deserialize struct entry (" << idx << ")'s title";
            }

            if (auto fields_array = entry[serial::kFields].as_array())
            {
                struct_entry.fields.reserve(fields_array->size());
                for (size_t i = 0; i < fields_array->size(); ++i)
                {
                    auto table = fields_array->get(i)->as_table();
                    if (!table)
                    {
                        entry_failed = true;
                        LOG.error(kIO) << "Cannot deserialize struct entry ("
                            << idx << ")'s field (" << i << ")'s as table";
                        continue;
                    }

                    const auto& subnode = *table;
                    std::string field_name;

                    if (auto name = subnode[serial::kFieldName].value<std::string>())
                        field_name = *name;
                    else
                    {
                        entry_failed = true;
                        LOG.error(kIO) << "Cannot deserialize struct entry ("
                            << idx << ")'s field (" << i << ")'s name";
                        continue;
                    }

                    try
                    {
                        auto type = Serializer<Type>{}.deserialize(subnode[serial::kType]);
                        struct_entry.fields.push_back(std::make_pair(std::move(field_name), std::move(type)));
                    }
                    catch (const Error& e)
                    {
                        LOG.error(kIO) << "Cannot deserialize struct entry ("
                            << idx << ")'s field (" << i << ") type: " << e.what();
                        continue;
                    }
                }
            }

            if (!entry_failed)
            {
                auto& v = ctx.user_lut[struct_entry.user];
                if (v.count++ == 0)
                    v.first_index = idx;

                ctx.entries.push_back(std::move(struct_entry));
            }
            else
                failed = true;
        }
        else
        {
            failed = true;
            LOG.error(kIO) << "Cannot deserialize struct entry (" << idx << ")";
        }

        idx++;
    });

    for (auto [user, v] : ctx.user_lut)
    {
        if (v.count > 1)
        {
            failed = true;
            LOG.error(kIO) << "Struct registry serialization contains "
                << v.count << " duplicates of the user instance #" << user;
        }

        if (read().exists(user))
        {
            failed = true;
            LOG.error(kIO) << "Struct registry cannot deserialize user instance #"
                << user << " because it already exists in registry";
        }
    }

    if (failed || !validate_recursion(read(), ctx))
        return;

    for (auto&& entry : ctx.entries)
    {
        if (!insert_raw(entry.user, Element{ .title = std::move(entry.title), .fields = entry.fields }))
        {
            failed = true;
            LOG.error(kIO) << "Struct registry unable to insert user instance #" << entry.user;
        }
    }

    rebuild();

    if (!failed)
        LOG.debug(kIO) << "Struct registry deserialization successful";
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
            field.insert(serial::kFieldName, name);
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

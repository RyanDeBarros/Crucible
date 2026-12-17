#include <crucible/core/typing/serialization.hpp>

#include <crucible/core/typing/type.hpp>

#include <crucible/core/logging/logger.hpp>

#include <crucible/core/util/error.hpp>

namespace crucible::core
{

using namespace typing;

namespace serial
{

static const char* const kKind = "kind";
static const char* const kUser = "user";
static const char* const kUnderlying = "underlying";

}

toml::table Serializer<Type>::serialize(const Type& type) const
{
    toml::table table;

    const auto simplex = type.simplex();
    table.insert(serial::kKind, static_cast<int64_t>(simplex.kind));
    table.insert(serial::kUser, static_cast<int64_t>(simplex.user));

    const auto argcount = simplex.argcount();
    if (argcount > 0)
    {
        toml::array underlying_array;
        underlying_array.reserve(argcount);
        for (size_t i = 0; i < argcount; ++i)
            underlying_array.push_back(serialize(type.underlying(i)));
        table.insert(serial::kUnderlying, std::move(underlying_array));
    }

    return table;
}

Type Serializer<Type>::deserialize(const toml::node_view<const toml::node> node) const
{
    Simplex simplex;

    if (auto kind = node[serial::kKind].value<int64_t>())
        simplex.kind = static_cast<Kind>(*kind);
    else
        throw Error("Cannot deserialize kind");

    if (auto user = node[serial::kUser].value<int64_t>())
        simplex.user = static_cast<UserInstance>(*user);

    std::array<std::optional<Type>, 2> underlying_array;
    if (auto underlying = node[serial::kUnderlying].as_array())
    {
        if (underlying->size() > 2)
        {
            THROW_BUILT_ERROR("Cannot deserialize underlying array. Length ("
                << underlying->size() << ") is greater than the limit (2)"
            );
        }

        for (size_t i = 0; i < underlying->size(); ++i)
        {
            try
            {
                underlying_array[i] = deserialize(toml::node_view<const toml::node>(*underlying->get(i)));
            }
            catch (const Error& e)
            {
                THROW_BUILT_ERROR("Cannot deserialize underlying type (" << i << "): " << e.what());
            }
        }
    }

    size_t argcount = 0;
    while (argcount < underlying_array.size() && underlying_array.at(argcount).has_value())
        ++argcount;

    if (argcount != simplex.argcount())
    {
        THROW_BUILT_ERROR("Underlying type array length (" << argcount
            << ") does not match required simplex argcount (" << simplex.argcount() << ")");
    }

    return Type::make_generic(
        simplex,
        argcount > 0 ? &*underlying_array[0] : nullptr,
        argcount > 1 ? &*underlying_array[1] : nullptr);
}

} // crucible::core

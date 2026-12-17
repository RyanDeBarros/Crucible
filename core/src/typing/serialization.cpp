#include <crucible/core/typing/serialization.hpp>

#include <crucible/core/typing/type.hpp>

#include <crucible/core/logging/logger.hpp>

namespace crucible::core::typing
{

namespace serial
{

static const char* const kKind = "kind";
static const char* const kUser = "user";
static const char* const kUnderlying = "underlying";

}

SerializeErrorBuilder::operator SerializeError() const
{
    return SerializeError(stream_.str());
}

toml::table Serializer<Type>::serialize(const Type& type) const
{
    // TODO
}

Type Serializer<Type>::deserialize(const toml::node_view<const toml::table> table) const
{
    Simplex simplex;

    if (auto kind = table[serial::kKind].value<int64_t>())
        simplex.kind = static_cast<Kind>(*kind);
    else
        throw SerializeError("Cannot deserialize kind");

    if (auto user = table[serial::kUser].value<int64_t>())
        simplex.user = static_cast<UserInstance>(*user);

    std::array<std::optional<Type>, 2> underlying_array;
    if (auto underlying = table[serial::kUnderlying].as_array())
    {
        if (underlying->size() > 2)
        {
            THROW_SERIALIZE_ERROR("Cannot deserialize underlying array. Length ("
                << underlying->size() << ") is greater than the limit (2)"
            );
        }

        for (size_t i = 0; i < underlying->size(); ++i)
        {
            if (auto subtable = underlying->get(i)->as_table())
            {
                try
                {
                    underlying_array[i] = deserialize((toml::node_view<const toml::table>)*subtable);
                }
                catch (const SerializeError& e)
                {
                    THROW_SERIALIZE_ERROR("Cannot deserialize underlying type (" << i << "): " << e.what());
                }
            }
            else
            {
                THROW_SERIALIZE_ERROR("Cannot deserialize underlying type (" << i << ") as table");
            }
        }
    }

    size_t argcount = 0;
    while (argcount < underlying_array.size() && underlying_array[argcount].has_value())
        ++argcount;

    if (argcount != simplex.argcount())
    {
        THROW_SERIALIZE_ERROR("Underlying type array length (" << argcount
            << ") does not match required simplex argcount (" << simplex.argcount() << ")");
    }

    try
    {
        return Type::make_generic(
            simplex,
            argcount > 0 ? &*underlying_array[0] : nullptr,
            argcount > 1 ? &*underlying_array[1] : nullptr);
    }
    catch (const std::runtime_error& e) // TODO make_generic should throw generic error already
    {
        throw SerializeError(e.what());
    }
}

} // crucible::core::typing

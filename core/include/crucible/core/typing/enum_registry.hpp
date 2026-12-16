#pragma once

#include <crucible/core/typing/simplex.hpp>

#include <crucible/core/util/registry.hpp>

namespace crucible::core::typing
{

struct EnumTemplate
{
    std::string title;
    std::vector<std::string> names;
};

class EnumRegistry final
    : public Registry<EnumRegistry, EnumTemplate, UserInstance>
{
};

extern EnumRegistry gEnumRegistry;

} // crucible::core::typing

namespace crucible::core::detail
{

template<>
class WriteView<typing::EnumRegistry>
    : public WriteViewBase<typing::EnumRegistry>
{
public:
    void deserialize(std::istream& stream);
};

template<>
class ReadView<typing::EnumRegistry>
    : public ReadViewBase<typing::EnumRegistry>
{
public:
    std::string enum_title(typing::UserInstance user) const;
    std::string enum_name(typing::UserInstance user, uint64_t index) const;
    uint64_t enum_count(typing::UserInstance user) const;

    void serialize(std::ostream& stream) const;
};

} // crucible::core::detail

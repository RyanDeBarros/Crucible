#pragma once

#include <crucible/core/typing/simplex.hpp>

#include <crucible/core/util/registry.hpp>

namespace crucible::core::typing
{

class Type;

struct StructTemplate;

class StructRegistry final
    : public Registry<StructRegistry, StructTemplate, UserInstance>
{
};

struct StructTemplate
{
    std::string title;
    std::vector<std::pair<std::string, Type>> fields;

    bool valid() const;
    bool recursive(const StructRegistry::ReadView view, UserInstance top_struct) const;
    void assert_valid() const;
};

extern StructRegistry gStructRegistry;

} // namespace crucible::core::typing

namespace crucible::core::detail
{

template<>
class WriteView<typing::StructRegistry>
    : public WriteViewBase<typing::StructRegistry>
{
public:
    typing::UserInstance add(typing::StructTemplate tmpl);

    void deserialize(std::istream& stream);

private:
    using WriteViewBase<typing::StructRegistry>::add;
};

template<>
class ReadView<typing::StructRegistry>
    : public ReadViewBase<typing::StructRegistry>
{
public:
    std::string struct_title(typing::UserInstance user) const;
    size_t struct_field_count(typing::UserInstance user) const;
    std::string struct_field_name(typing::UserInstance user, uint64_t index) const;
    typing::Type struct_field_type(typing::UserInstance user, uint64_t index) const;
    typing::Type struct_field_type(typing::UserInstance user, const std::string_view name) const;

    void serialize(std::ostream& stream) const;
};

} // crucible::core::detail

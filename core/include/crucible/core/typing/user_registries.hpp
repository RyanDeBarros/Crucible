#pragma once

#include <crucible/core/typing/kind.hpp>

#include <crucible/core/util/registry.hpp>

namespace crucible::core::typing
{

class Type;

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

struct StructTemplate
{
    std::string title;
    std::vector<std::pair<std::string, Type>> fields;

    bool valid() const;
    void assert_valid() const;
};

class StructRegistry final
    : public Registry<StructRegistry, StructTemplate, UserInstance>
{
};

extern StructRegistry gStructRegistry;

} // namespace crucible::core::typing

namespace crucible::core::detail
{

template<>
class WriteView<typing::EnumRegistry>
    : public WriteViewBase<typing::EnumRegistry>
{
public:
    // TODO implicitly convert to ReadView so we don't need to repeat these getters
    std::string enum_title(typing::UserInstance user) const;
    std::string enum_name(typing::UserInstance user, uint64_t index) const;
    uint64_t enum_count(typing::UserInstance user) const;

    void serialize(std::ostream& stream);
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
};

template<>
class WriteView<typing::StructRegistry>
    : public WriteViewBase<typing::StructRegistry>
{
public:
    typing::UserInstance add(typing::StructTemplate tmpl);

    std::string struct_title(typing::UserInstance user) const;
    size_t struct_field_count(typing::UserInstance user) const;
    std::string struct_field_name(typing::UserInstance user, uint64_t index) const;
    typing::Type struct_field_type(typing::UserInstance user, uint64_t index) const;
    typing::Type struct_field_type(typing::UserInstance user, const std::string_view name) const;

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
};

} // crucible::core::detail

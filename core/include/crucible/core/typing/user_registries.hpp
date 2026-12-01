#pragma once

#include <crucible/core/typing/kind.hpp>

#include <crucible/core/utility/registry.hpp>

namespace crucible::core::typing
{

class Type;

struct EnumTemplate
{
    std::string title;
    std::vector<std::string> names;
};

class EnumRegistry final
    : public Registry<EnumTemplate, UserInstance>
{
    using Super = Registry<EnumTemplate, UserInstance>;

public:
    class WriteView;

    class ReadView
        : public Super::ReadView<EnumRegistry, ReadView>
    {
    public:
        using SuperView = Super::ReadView<EnumRegistry, ReadView>;
        using Lock = Super::ReadLock<EnumRegistry, ReadView>;

    protected:
        friend Lock;
        friend Super::WriteLock<EnumRegistry, WriteView, ReadView>;

    public:
        std::string enum_title(UserInstance user) const;
        std::string enum_name(UserInstance user, uint64_t index) const;
        uint64_t enum_count(UserInstance user) const;
    };

    class WriteView
        : public Super::WriteView<EnumRegistry, WriteView, ReadView>
    {
    public:
        using SuperView = Super::WriteView<EnumRegistry, WriteView, ReadView>;
        using Lock = Super::WriteLock<EnumRegistry, WriteView, ReadView>;

    protected:
        friend Lock;

    public:
        std::string enum_title(UserInstance user) const;
        std::string enum_name(UserInstance user, uint64_t index) const;
        uint64_t enum_count(UserInstance user) const;
    };

    using WriteLock = WriteView::Lock;
    using ReadLock = ReadView::Lock;

    WriteLock write();
    ReadLock read() const;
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
    : public Registry<StructTemplate, UserInstance>
{
    using Super = Registry<StructTemplate, UserInstance>;

public:
    class WriteView;

    class ReadView
        : public Super::ReadView<StructRegistry, ReadView>
    {
    public:
        using SuperView = Super::ReadView<StructRegistry, ReadView>;
        using Lock = Super::ReadLock<StructRegistry, ReadView>;

    protected:
        friend Lock;
        friend Super::WriteLock<StructRegistry, WriteView, ReadView>;

    public:
        std::string struct_title(UserInstance user) const;
        size_t struct_field_count(UserInstance user) const;
        std::string struct_field_name(UserInstance user, uint64_t index) const;
        Type struct_field_type(UserInstance user, uint64_t index) const;
        Type struct_field_type(UserInstance user, const std::string_view name) const;
    };

    class WriteView
        : public Super::WriteView<StructRegistry, WriteView, ReadView>
    {
    public:
        using SuperView = Super::WriteView<StructRegistry, WriteView, ReadView>;
        using Lock = Super::WriteLock<StructRegistry, WriteView, ReadView>;

    protected:
        friend Lock;

    public:
        UserInstance add(StructTemplate tmpl);

        std::string struct_title(UserInstance user) const;
        size_t struct_field_count(UserInstance user) const;
        std::string struct_field_name(UserInstance user, uint64_t index) const;
        Type struct_field_type(UserInstance user, uint64_t index) const;
        Type struct_field_type(UserInstance user, const std::string_view name) const;

    private:
        using SuperView::add;
    };

    using WriteLock = WriteView::Lock;
    using ReadLock = ReadView::Lock;

    WriteLock write();
    ReadLock read() const;
};

extern StructRegistry gStructRegistry;

} // namespace crucible::core::typing

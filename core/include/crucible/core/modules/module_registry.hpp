#pragma once

#include <crucible/core/modules/module.hpp>

#include <crucible/core/utility/registry.hpp>

namespace crucible::core::modules
{

class ModuleRegistry
    : public Registry<Module, ModuleId>
{
    using Super = Registry<Module, ModuleId>;

public:
    class WriteView;

    class ReadView
        : public Super::ReadView<ModuleRegistry, ReadView>
    {
    public:
        using SuperView = Super::ReadView<ModuleRegistry, ReadView>;
        using Lock = Super::ReadLock<ModuleRegistry, ReadView>;

    protected:
        friend Lock;
        friend Super::WriteLock<ModuleRegistry, WriteView, ReadView>;

    public:
        typing::Type module_type(ModuleId id) const;
    };

    class WriteView
        : public Super::WriteView<ModuleRegistry, WriteView, ReadView>
    {
    public:
        using SuperView = Super::WriteView<ModuleRegistry, WriteView, ReadView>;
        using Lock = Super::WriteLock<ModuleRegistry, WriteView, ReadView>;

    protected:
        friend Lock;

    public:
        ModuleId create(typing::Storage storage, Metadata metadata);
        typing::Type module_type(ModuleId id) const;
    };

    using WriteLock = WriteView::Lock;
    using ReadLock = ReadView::Lock;

    WriteLock write();
    ReadLock read() const;
};

extern ModuleRegistry gModuleRegistry;

} // crucible::core::modules

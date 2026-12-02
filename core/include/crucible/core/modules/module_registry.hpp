#pragma once

#include <crucible/core/modules/module.hpp>

#include <crucible/core/utility/registry.hpp>

namespace crucible::core::modules
{

class ModuleRegistry
    : public Registry<ModuleRegistry, Module, ModuleId>
{
public:
    WriteLock write();
    ReadLock read() const;
};

extern ModuleRegistry gModuleRegistry;

} // crucible::core::modules

namespace crucible::core
{

template<>
class ReadView<modules::ModuleRegistry>
    : public ReadViewBase<modules::ModuleRegistry>
{
public:
    typing::Type module_type(modules::ModuleId id) const;
};

template<>
class WriteView<modules::ModuleRegistry>
    : public WriteViewBase<modules::ModuleRegistry>
{
public:
    modules::ModuleId create(typing::Storage storage, modules::Metadata metadata);
    typing::Type module_type(modules::ModuleId id) const;
};

} // crucible::core

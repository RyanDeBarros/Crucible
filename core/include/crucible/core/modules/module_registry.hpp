#pragma once

#include <crucible/core/modules/module.hpp>

#include <crucible/core/util/registry.hpp>

namespace crucible::core::modules
{

class ModuleRegistry final
    : public Registry<ModuleRegistry, Module, ModuleId>
{
};

extern ModuleRegistry gModuleRegistry;

} // crucible::core::modules

namespace crucible::core::detail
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

private:
    using WriteViewBase<modules::ModuleRegistry>::add;
};

} // crucible::core::detail

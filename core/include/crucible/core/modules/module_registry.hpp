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
    ModuleId create(const Lock& lock, typing::Storage storage, Metadata metadata);

    typing::Type module_type(const Lock& lock, ModuleId id) const;
};

extern ModuleRegistry gModuleRegistry;

} // crucible::core::modules

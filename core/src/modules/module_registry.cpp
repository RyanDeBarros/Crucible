#include <crucible/core/modules/module_registry.hpp>

namespace crucible::core::modules
{

ModuleRegistry gModuleRegistry{};

} // crucible::core::modules

namespace crucible::core::detail
{

using namespace modules;

ModuleId WriteView<ModuleRegistry>::create(typing::Storage storage, Metadata metadata)
{
    ModuleId id = registry_.add_unsafe({ .storage = std::move(storage), .metadata = std::move(metadata) });
    registry_.set_unsafe(id)->address = id;
    return id;
}

typing::Type WriteView<ModuleRegistry>::module_type(ModuleId id) const
{
    return get(id).storage.type();
}

typing::Type ReadView<ModuleRegistry>::module_type(ModuleId id) const
{
    return get(id).storage.type();
}

} // crucible::core::detail

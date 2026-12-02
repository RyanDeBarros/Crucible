#include <crucible/core/modules/module_registry.hpp>

namespace crucible::core::modules
{

ModuleRegistry gModuleRegistry{};

ModuleRegistry::WriteLock ModuleRegistry::write()
{
    return WriteLock(*this);
}

ModuleRegistry::ReadLock ModuleRegistry::read() const
{
    return ReadLock(*this);
}

} // crucible::core::modules

namespace crucible::core
{

using namespace modules;

ModuleId WriteView<ModuleRegistry>::create(typing::Storage storage, Metadata metadata)
{
    ModuleId id = registry_.add_unsafe({ .storage = std::move(storage), .metadata = std::move(metadata) });
    registry_.get_unsafe(id).address = id;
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

} // crucible::core

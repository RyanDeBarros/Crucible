#include <crucible/core/modules/module_registry.hpp>

namespace crucible::core::modules
{

ModuleRegistry gModuleRegistry{};

ModuleId ModuleRegistry::WriteView::create(typing::Storage storage, Metadata metadata)
{
    ModuleId id = registry_.add_unsafe({ .storage = std::move(storage), .metadata = std::move(metadata) });
    registry_.get_unsafe(id).address = id;
    return id;
}

typing::Type ModuleRegistry::WriteView::module_type(ModuleId id) const
{
    return get(id).storage.type();
}

typing::Type ModuleRegistry::ReadView::module_type(ModuleId id) const
{
    return get(id).storage.type();
}

ModuleRegistry::WriteLock ModuleRegistry::write()
{
    return WriteLock(*this);
}

ModuleRegistry::ReadLock ModuleRegistry::read() const
{
    return ReadLock(*this);
}

} // crucible::core::modules

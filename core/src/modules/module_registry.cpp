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
    auto [id, element] = registry_.add_silent_unsafe({ .storage = std::move(storage), .metadata = std::move(metadata) });
    registry_.set_silent_unsafe(id).address = id;
    registry_.on_add_unsafe(id, *element);
    return id;
}

typing::Type ReadView<ModuleRegistry>::module_type(ModuleId id) const
{
    return get(id).storage.type();
}

} // crucible::core::detail

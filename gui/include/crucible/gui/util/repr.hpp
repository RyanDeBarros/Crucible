#pragma once

#include <crucible/core/typing/enum_registry.hpp>
#include <crucible/core/typing/struct_registry.hpp>
#include <crucible/core/typing/type.hpp>

#include <QString>

namespace crucible::gui
{

extern QString hexToString(size_t num);

extern QString typeToString(
    core::typing::EnumRegistry::ReadView enum_view,
    core::typing::StructRegistry::ReadView struct_view,
    const core::typing::Type& type);

extern QString typeToString(const core::typing::Type& type);

extern QString simplexToString(
    core::typing::EnumRegistry::ReadView enum_view,
    core::typing::StructRegistry::ReadView struct_view,
    const core::typing::Simplex simplex);

extern QString simplexToString(const core::typing::Simplex simplex);

extern bool reservedTypeName(const QString& name);
extern bool validCharactersInTypeName(const QString& name);

} // crucible::gui

#pragma once

#include <crucible/core/typing/user_registries.hpp>

#include <crucible/core/typing/type.hpp>

#include <QString>

namespace crucible::gui
{

extern QString typeToString(
    const core::typing::EnumRegistry::ReadView& enum_view,
    const core::typing::StructRegistry::ReadView& struct_view,
    const core::typing::Type& type);

extern QString typeToString(const core::typing::Type& type);

extern QString simplexToString(
    const core::typing::EnumRegistry::ReadView& enum_view,
    const core::typing::StructRegistry::ReadView& struct_view,
    const core::typing::Simplex simplex);

extern QString simplexToString(const core::typing::Simplex simplex);

extern bool reservedTypeName(const QString& name);
extern bool validCharactersInTypeName(const QString& name);

} // crucible::gui

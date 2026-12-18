#pragma once

#include <crucible/gui/util/reg_views.hpp>

#include <QString>

namespace crucible::core::typing
{

struct Simplex;
class Type;

} // crucible::core::typing

namespace crucible::gui
{

extern QString hexToString(size_t num);

extern QString typeToString(EnumsReadView enums, StructsReadView structs, const core::typing::Type& type);
extern QString typeToString(const core::typing::Type& type);

extern QString simplexToString(EnumsReadView enums, StructsReadView structs, core::typing::Simplex simplex);
extern QString simplexToString(const core::typing::Simplex simplex);

extern bool reservedTypeName(const QString& name);
extern bool validCharactersInTypeName(const QString& name);

} // crucible::gui

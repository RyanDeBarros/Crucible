#pragma once

namespace crucible::core
{

namespace detail
{

template<typename Registry>
class ReadView;

template<typename Registry>
class WriteView;

} // detail

namespace typing
{

class EnumRegistry;
class StructRegistry;

} // typing

namespace modules
{

class ModuleRegistry;

} // modules

} // crucible::core

namespace crucible::gui
{

using EnumsReadView = core::detail::ReadView<core::typing::EnumRegistry>;
using EnumsWriteView = core::detail::WriteView<core::typing::EnumRegistry>;

using StructsReadView = core::detail::ReadView<core::typing::StructRegistry>;
using StructsWriteView = core::detail::WriteView<core::typing::StructRegistry>;

using ModulesReadView = core::detail::ReadView<core::modules::ModuleRegistry>;
using ModulesWriteView = core::detail::WriteView<core::modules::ModuleRegistry>;

} // crucible::gui

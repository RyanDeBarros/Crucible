#pragma once

#include <crucible/core/logging/log_category.hpp>

class QColor;

namespace crucible::gui
{

extern const core::LogCategory kApp;
extern const core::LogCategory kQt;
extern const core::LogCategory kLog;
extern const core::LogCategory kModules;
extern const core::LogCategory kOpGraph;

extern QColor logCategoryColor(const core::LogCategory& category);

} // crucible::gui

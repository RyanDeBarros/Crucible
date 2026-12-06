#pragma once

#include <QColor>

namespace crucible::gui
{

enum class Color
{
    None,

    Debug,
    Info,
    Warning,
    Error,
};

extern QColor loadColor(Color color);

} // crucible::gui

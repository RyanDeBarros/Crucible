#pragma once

#include <crucible/gui/util/colors.hpp>

class QString;
class QWidget;

namespace crucible::gui
{

enum class StyleSheet
{
    MainWindow,
    Separator,
    ToggleIcon,
};

extern const QString& loadStyleSheet(StyleSheet stylesheet);

extern void setOutline(QWidget& widget, Color color, uint thickness = 1);

} // crucible::gui

#pragma once

class QString;
class QWidget;

namespace crucible::gui
{

enum class Color;

enum class StyleSheet
{
    MainWindow,
    ToggleIcon,
};

extern const QString& loadStyleSheet(StyleSheet stylesheet);

extern void setOutline(QWidget& widget, Color color, unsigned int thickness = 1, unsigned int radius = 0);

} // crucible::gui

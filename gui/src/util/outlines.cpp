#include <crucible/gui/util/outlines.hpp>

#include <QWidget>
#include <QString>

namespace crucible::gui
{

// TODO remove error/warning bool and tooltip parameters. Use addErrorOutline(), addWarningOutline(), and removeOutline()

void syncErrorOutline(QWidget& widget, bool error, const QString& tooltip)
{
    if (error)
    {
        widget.setStyleSheet(QStringLiteral("QWidget { border: 1px solid #DC5A5A; }"));
        widget.setToolTip(tooltip);
    }
    else
    {
        widget.setStyleSheet({});
        widget.setToolTip({});
    }
}

void syncWarningOutline(QWidget& widget, bool warning, const QString& tooltip)
{
    if (warning)
    {
        widget.setStyleSheet(QStringLiteral("QWidget { border: 1px solid #DCAA46; }"));
        widget.setToolTip(tooltip);
    }
    else
    {
        widget.setStyleSheet({});
        widget.setToolTip({});
    }
}

} // crucible::gui

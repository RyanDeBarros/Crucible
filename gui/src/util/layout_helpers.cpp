#include <crucible/gui/util/layout_helpers.hpp>

#include <crucible/gui/util/colors.hpp>

#include <QFrame>
#include <QHBoxLayout>
#include <QVBoxLayout>

namespace crucible::gui
{

QFrame* addSeparator(QHBoxLayout& layout, unsigned int thickness)
{
    auto* line = new QFrame();
    line->setFrameShape(QFrame::VLine);
    line->setStyleSheet(QStringLiteral(R"(
        QFrame[frameShape="5"] {
            border: none;
            background-color: "%1";
            max-width: %2px;
            min-width: %2px;
        }
    )").arg(loadColor(Color::Separator).name(), QString::number(thickness)));
    layout.addWidget(line);
    return line;
}

QFrame* addSeparator(QVBoxLayout& layout, unsigned int thickness)
{
    auto* line = new QFrame();
    line->setFrameShape(QFrame::HLine);
    line->setStyleSheet(QStringLiteral(R"(
        QFrame[frameShape="4"] {
            border: none;
            background-color: "%1";
            max-height: %2px;
            min-height: %2px;
        }
    )").arg(loadColor(Color::Separator).name(), QString::number(thickness)));
    layout.addWidget(line);
    return line;
}

} // crucible::gui

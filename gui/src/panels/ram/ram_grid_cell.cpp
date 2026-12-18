#include <crucible/gui/panels/ram/ram_grid_cell.hpp>

#include <crucible/gui/storage/modules/module_info_cell.hpp>

#include <crucible/gui/util/colors.hpp>

#include <QMouseEvent>
#include <QPainter>
#include <QVBoxLayout>

namespace crucible::gui
{

RamGridCell::RamGridCell(const core::modules::Module& module, QWidget* parent)
    : QFrame(parent)
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);

    info_ = new ModuleInfoCell(module, this);
    layout->addWidget(info_, 0, Qt::AlignCenter);

    setFrameShape(QFrame::StyledPanel);

    setCursor(Qt::PointingHandCursor);
    setAttribute(Qt::WA_Hover);
    setMouseTracking(true);
}

const ModuleInfoCell& RamGridCell::info() const
{
    return *info_;
}

ModuleInfoCell& RamGridCell::info()
{
    return *info_;
}

void RamGridCell::enterEvent(QEnterEvent* event)
{
    hovered_ = true;
    update();

    QFrame::enterEvent(event);
}

void RamGridCell::leaveEvent(QEvent* event)
{
    hovered_ = false;
    update();

    QFrame::leaveEvent(event);
}

void RamGridCell::mousePressEvent(QMouseEvent* event)
{
    pressed_ = event->button() == Qt::LeftButton;
    update();

    QWidget::mousePressEvent(event);
}

void RamGridCell::mouseReleaseEvent(QMouseEvent* event)
{
    const bool was_pressed = pressed_;
    pressed_ = false;
    update();

    if (was_pressed && event->button() == Qt::LeftButton && rect().contains(event->position().toPoint()))
    {
        Q_EMIT clicked();
        event->accept();
        return;
    }

    QWidget::mouseReleaseEvent(event);
}

void RamGridCell::paintEvent(QPaintEvent* event)
{
    QFrame::paintEvent(event);

    if (hovered_)
    {
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);

        QPen pen(loadColor(Color::Hover), 2);
        painter.setPen(pen);
        painter.setBrush(Qt::NoBrush);

        painter.drawRect(rect().adjusted(1, 1, -1, -1));
    }

    if (pressed_)
    {
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);

        QPen pen(loadColor(Color::SelectedOutline), 3);
        painter.setPen(pen);
        painter.setBrush(Qt::NoBrush);

        painter.drawRect(rect().adjusted(1, 1, -1, -1));
    }
}

} // crucible::gui

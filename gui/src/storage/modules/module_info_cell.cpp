#include <crucible/gui/storage/modules/module_info_cell.hpp>

#include <crucible/gui/util/repr.hpp>

#include <crucible/core/modules/module.hpp>

#include <QLabel>
#include <QMouseEvent>
#include <QVBoxLayout>

namespace crucible::gui
{

// TODO use reg views instead of including registries in headers in dialogs/* files

ModuleInfoCell::ModuleInfoCell(const core::modules::Module& module, QWidget* parent)
    : QWidget(parent)
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setAlignment(Qt::AlignCenter);

    layout->addStretch();

    name_ = new QLabel();
    name_->setAlignment(Qt::AlignCenter);
    layout->addWidget(name_);

    id_ = new QLabel();
    id_->setAlignment(Qt::AlignCenter);
    layout->addWidget(id_);

    type_ = new QLabel();
    type_->setAlignment(Qt::AlignCenter);
    layout->addWidget(type_);

    layout->addStretch();

    update(module);
}

void ModuleInfoCell::update(const core::modules::Module& module)
{
    name_->setText(QString::fromStdString(module.metadata.name));
    id_->setText(hexToString(static_cast<size_t>(module.address)));
    type_->setText(typeToString(module.storage.type()));
}

void ModuleInfoCell::mousePressEvent(QMouseEvent* event)
{
    pressed_ = event->button() == Qt::LeftButton;
    QWidget::mousePressEvent(event);
}

void ModuleInfoCell::mouseReleaseEvent(QMouseEvent* event)
{
    const bool was_pressed = pressed_;
    pressed_ = false;

    if (was_pressed && event->button() == Qt::LeftButton && rect().contains(event->position().toPoint()))
    {
        Q_EMIT clicked();
        event->accept();
        return;
    }

    QWidget::mouseReleaseEvent(event);
}

} // crucible::gui

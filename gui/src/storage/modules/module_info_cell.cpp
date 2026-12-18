#include <crucible/gui/storage/modules/module_info_cell.hpp>

#include <crucible/gui/util/repr.hpp>

#include <crucible/core/modules/module_registry.hpp>

#include <QLabel>
#include <QMouseEvent>
#include <QVBoxLayout>

namespace crucible::gui
{

// TODO use reg views instead of including registries in headers in dialogs/* files
ModuleInfoCell::ModuleInfoCell(const ModulesReadView& view, ModId module, QWidget* parent)
    : QWidget(parent)
    , module_(module)
{
    auto* layout = new QVBoxLayout(this);

    const auto& mod = view.get(module_);

    name_ = new QLabel(QString::fromStdString(mod.metadata.name));
    layout->addWidget(name_);

    id_ = new QLabel(hexToString(static_cast<size_t>(mod.address)));
    layout->addWidget(id_);

    type_ = new QLabel(typeToString(mod.storage.type()));
    layout->addWidget(type_);

    layout->addStretch();
}

ModuleInfoCell::ModId ModuleInfoCell::module() const
{
    return module_;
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
        Q_EMIT clicked(module_);
        event->accept();
        return;
    }

    QWidget::mouseReleaseEvent(event);
}

} // crucible::gui

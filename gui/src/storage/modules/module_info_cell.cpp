#include <crucible/gui/storage/modules/module_info_cell.hpp>

#include <crucible/gui/util/repr.hpp>

#include <crucible/core/modules/module.hpp>

#include <QLabel>
#include <QVBoxLayout>

namespace crucible::gui
{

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

} // crucible::gui

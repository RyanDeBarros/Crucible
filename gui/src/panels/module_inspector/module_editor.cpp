#include <crucible/gui/panels/module_inspector/module_editor.hpp>

#include <crucible/gui/storage/data_entry/data_entry_widget.hpp>

#include <crucible/gui/storage/type_selector/type_selector.hpp>

#include <crucible/gui/util/repr.hpp>

#include <crucible/core/modules/module.hpp>
#include <crucible/core/modules/module_registry.hpp>

#include <QFormLayout>
#include <QLineEdit>
#include <QStackedWidget>
#include <QVBoxLayout>

#include <generated/strings.h>

namespace crucible::gui
{

ModuleEditor::ModuleEditor(QWidget* parent)
    : QWidget(parent)
{
    auto* layout = new QVBoxLayout(this);

    auto* hbox = new QFormLayout();

    name_ = new QLineEdit(this);
    name_->setReadOnly(true);
    connect(name_, &QLineEdit::editingFinished, this, &ModuleEditor::titleChanged);
    hbox->addRow(en::Modules.Name(), name_);

    address_ = new QLineEdit(this);
    address_->setReadOnly(true);
    hbox->addRow(en::Modules.Address(), address_);

    type_ = new TypeSelector();
    type_->setReadOnly(true);
    hbox->addRow(en::Modules.Type(), type_);

    layout->addLayout(hbox);

    data_entry_holder_ = new QStackedWidget(this);
    layout->addWidget(data_entry_holder_, 1);
}

void ModuleEditor::titleChanged()
{
    if (module_ != core::modules::ModuleId{})
    {
        auto lock = core::modules::gModuleRegistry.write();
        lock().set(module_)->metadata.name = name_->text().toStdString();
    }
}

void ModuleEditor::assignModule(core::modules::ModuleId module)
{
    module_ = module;

    // TODO element observer that calls unassignedModule() on remove and updates data entry on modify

    auto lock = core::modules::gModuleRegistry.read();
    const auto& mod = lock().get(module);

    {
        QSignalBlocker blocker(name_);
        name_->setText(QString::fromStdString(mod.metadata.name));
    }

    name_->setReadOnly(false);
    address_->setText(hexToString(mod.address));
    type_->setType(mod.storage.type());

    while (data_entry_holder_->count() > 0)
    {
        auto* old = data_entry_holder_->widget(0);
        data_entry_holder_->removeWidget(old);
        delete old;
    }

    data_entry_ = DataEntryWidget::makeNew(mod.storage.type(), this);
    data_entry_->setData(mod.storage.state(), mod.storage.payload());
    data_entry_holder_->addWidget(data_entry_);
    data_entry_holder_->setCurrentIndex(0);
}

void ModuleEditor::unassignModule()
{
    module_ = {};

    {
        QSignalBlocker blocker(name_);
        name_->setText({});
    }

    name_->setReadOnly(true);
    address_->setText({});
    type_->setType({});

    while (data_entry_holder_->count() > 0)
    {
        auto* old = data_entry_holder_->widget(0);
        data_entry_holder_->removeWidget(old);
        delete old;
    }

    data_entry_ = nullptr;
}

} // crucible::gui

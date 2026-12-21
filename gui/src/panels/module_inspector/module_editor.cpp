#include <crucible/gui/panels/module_inspector/module_editor.hpp>

#include <crucible/gui/storage/data_entry/data_entry_widget.hpp>

#include <crucible/gui/storage/type_selector/type_selector.hpp>

#include <crucible/gui/util/layout_helpers.hpp>
#include <crucible/gui/util/repr.hpp>

#include <crucible/core/modules/module.hpp>
#include <crucible/core/modules/module_registry.hpp>

#include <QFormLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QStackedWidget>
#include <QVBoxLayout>

#include <generated/strings.h>

namespace crucible::gui
{

struct ModuleEditorObserver
    : public core::RegistryElementObserver<core::modules::ModuleRegistry>
{
    using Super = core::RegistryElementObserver<core::modules::ModuleRegistry>;

    ModuleEditor& editor_;

    ModuleEditorObserver(ModuleEditor& editor)
        : Super(core::modules::gModuleRegistry.write()())
        , editor_(editor)
    {
    }

    void on_remove(Handle handle) override
    {
        editor_.unassignModule();
    }
};

ModuleEditor::ModuleEditor(QWidget* parent)
    : QWidget(parent)
{
    auto* layout = new QVBoxLayout(this);

    auto* header = new QFormLayout();

    name_ = new QLineEdit(this);
    name_->setReadOnly(true);
    header->addRow(en::Modules.Name(), name_);

    address_ = new QLineEdit(this);
    address_->setReadOnly(true);
    header->addRow(en::Modules.Address(), address_);

    type_ = new TypeSelector();
    type_->setReadOnly(true);
    header->addRow(en::Modules.Type(), type_);

    layout->addLayout(header);
    addSeparator(*layout);

    data_entry_holder_ = new QStackedWidget(this);
    layout->addWidget(data_entry_holder_, 1);

    layout->addStretch();

    auto* footer = new QHBoxLayout();

    footer->addStretch();

    auto* apply = new QPushButton(en::Apply());
    connect(apply, &QPushButton::clicked, this, &ModuleEditor::applyChanges);
    footer->addWidget(apply);

    auto* revert = new QPushButton(en::Revert());
    connect(revert, &QPushButton::clicked, this, &ModuleEditor::revertChanges);
    footer->addWidget(revert);

    addSeparator(*layout);
    layout->addLayout(footer);
}

void ModuleEditor::assignModule(core::modules::ModuleId module)
{
    module_ = module;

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

void ModuleEditor::applyChanges()
{
    if (data_entry_ && module_ != core::modules::ModuleId{})
    {
        auto lock = core::modules::gModuleRegistry.write();
        auto set = lock().set(module_);
        set->storage = data_entry_->makeStorage();
        set->metadata.name = name_->text().toStdString();

        // reload
        data_entry_->setData(set->storage.state(), set->storage.payload());
    }
}

void ModuleEditor::revertChanges()
{
    auto lock = core::modules::gModuleRegistry.read();
    const auto& mod = lock().get(module_);
    data_entry_->setData(mod.storage.state(), mod.storage.payload());
}

} // crucible::gui

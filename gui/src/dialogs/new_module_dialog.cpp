#include <crucible/gui/dialogs/new_module_dialog.hpp>

#include <crucible/gui/storage/data_entry/data_entry_widget.hpp>

#include <crucible/gui/storage/type_selector/type_selector.hpp>

#include <crucible/core/modules/module_registry.hpp>

#include <QCoreApplication>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QStackedWidget>
#include <QVBoxLayout>

#include <generated/strings.h>

namespace crucible::gui
{

NewModuleDialog::NewModuleDialog(QWidget* parent)
    : ModalDialog(en::Modules.New(), QSize(720, 405), parent)
{
    auto* layout = new QVBoxLayout(this);
    
    layout->addLayout(initHeader());

    data_entry_holder_ = new QStackedWidget(this);
    layout->addWidget(data_entry_holder_, 1);

    auto* strip_layout = new QHBoxLayout();
    strip_layout->addStretch();

    create_button_ = new QPushButton(en::Modules.Create(), this);
    connect(create_button_, &QPushButton::clicked, this, &NewModuleDialog::createModule);
    create_button_->setDisabled(true);
    strip_layout->addWidget(create_button_);

    create_and_close_button_ = new QPushButton(en::Modules.CreateAndClose(), this);
    connect(create_and_close_button_, &QPushButton::clicked, this, &NewModuleDialog::createModuleAndClose);
    create_and_close_button_->setDisabled(true);
    strip_layout->addWidget(create_and_close_button_);

    layout->addLayout(strip_layout);
}

QFormLayout* NewModuleDialog::initHeader()
{
    auto* hbox = new QFormLayout();

    name_ = new QLineEdit();
    hbox->addRow(en::Modules.Name(), name_);

    type_ = new TypeSelector({ .filter = [](const core::typing::Simplex&) { return true; } });
    connect(type_, &TypeSelector::editingFinished, this, [this]() {
        while (data_entry_holder_->count() > 0)
        {
            auto* old = data_entry_holder_->widget(0);
            data_entry_holder_->removeWidget(old);
            delete old;
        }

        if (auto selected_type = type_->type().toType())
        {
            data_entry_ = DataEntryWidget::makeNew(*selected_type, this);
            data_entry_holder_->addWidget(data_entry_);
            data_entry_holder_->setCurrentIndex(0);

            create_button_->setDisabled(!data_entry_->isComplete());
            create_and_close_button_->setDisabled(!data_entry_->isComplete());
            connect(data_entry_, &DataEntryWidget::editingFinished, this, [this]() {
                create_button_->setDisabled(!data_entry_->isComplete());
                create_and_close_button_->setDisabled(!data_entry_->isComplete());
            });
        }
        else
        {
            data_entry_ = nullptr;
            create_button_->setDisabled(true);
            create_and_close_button_->setDisabled(true);
        }
    });
    hbox->addRow(en::Modules.Type(), type_);

    return hbox;
}

bool NewModuleDialog::createModule()
{
    if (!data_entry_)
        return false;

    auto lock = core::modules::gModuleRegistry.write();
    core::modules::Metadata metadata{
        .name = name_->text().toStdString()
    };
    lock().create(data_entry_->makeStorage(), std::move(metadata));
    return true;
}

bool NewModuleDialog::createModuleAndClose()
{
    if (createModule())
    {
        close();
        return true;
    }
    else
        return false;
}

} // crucible::gui

#include <crucible/gui/dialogs/new_module_dialog.hpp>

#include <crucible/gui/storage/data_entry/data_entry_widget.hpp>

#include <crucible/gui/storage/type_selector/type_selector.hpp>

#include <crucible/core/modules/module_registry.hpp>

#include <QFormLayout>
#include <QLabel>
#include <QLineEdit>
#include <QStackedWidget>
#include <QVBoxLayout>

namespace crucible::gui
{

static QString repr(core::modules::ModuleId id)
{
    return QString::fromStdString(std::format("0x{:08X}", id));
}

NewModuleDialog::NewModuleDialog(QWidget* parent)
    : ModalDialog(tr("New Module"), QSize(720, 405), parent)
{
    auto* layout = new QVBoxLayout(this);
    
    layout->addLayout(initHeader());

    data_entry_holder_ = new QStackedWidget(this);
    layout->addWidget(data_entry_holder_, 1);
}

QFormLayout* NewModuleDialog::initHeader()
{
    auto* hbox = new QFormLayout();

    title_ = new QLineEdit(this);
    hbox->addRow(tr("Name"), title_);

    type_ = new TypeSelector([](const core::typing::Simplex&) { return true; }, this);
    connect(type_, &TypeSelector::editingFinished, this, [this]() {
        while (data_entry_holder_->count() > 0)
        {
            auto* old = data_entry_holder_->widget(0);
            data_entry_holder_->removeWidget(old);
            old->deleteLater();
        }

        if (auto selected_type = type_->type().toType())
        {
            auto* widget = DataEntryWidget::makeNew(*selected_type, this);
            widget->fillLayout();
            data_entry_holder_->addWidget(widget);
            data_entry_holder_->setCurrentIndex(0);
        }
    });
    hbox->addRow(tr("Type"), type_);

    return hbox;
}

} // crucible::gui

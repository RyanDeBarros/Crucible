#include <crucible/gui/storage/data_entry/bool_data_entry.hpp>

#include <crucible/core/typing/storage.hpp>

#include <QCheckBox>
#include <QVBoxLayout>

#include <generated/strings.h>

namespace crucible::gui
{

BoolDataEntry::BoolDataEntry(QWidget* parent)
    : DataEntryWidget(Type::make_bool(), parent)
{
    check_box_ = new QCheckBox(en::Value(), this);

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addWidget(check_box_);
    layout->addStretch();

    connect(check_box_, &QCheckBox::checkStateChanged, this, &DataEntryWidget::editingFinished);
}

reflector::box BoolDataEntry::makePayload() const
{
    return reflector::make_box<core::typing::BoolPayload>(check_box_->isChecked());
}

DataEntryWidget::StorageState BoolDataEntry::storageState() const
{
    return StorageState::Initialized;
}

} // crucible::gui

#include <crucible/gui/storage/data_entry/float_data_entry.hpp>

#include <crucible/core/typing/storage.hpp>

#include <QDoubleSpinBox>
#include <QVBoxLayout>

namespace crucible::gui
{

FloatDataEntry::FloatDataEntry(QWidget* parent)
    : DataEntryWidget(Type::make_float(), parent)
{
    spin_box_ = new QDoubleSpinBox(this);
    spin_box_->setRange(std::numeric_limits<float>::min(), std::numeric_limits<float>::max());

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addWidget(spin_box_);
    layout->addStretch();

    connect(spin_box_, &QDoubleSpinBox::valueChanged, this, &DataEntryWidget::editingFinished);
}

reflector::box FloatDataEntry::makePayload() const
{
    return reflector::make_box<core::typing::FloatPayload>(spin_box_->value());
}

DataEntryWidget::StorageState FloatDataEntry::storageState() const
{
    return StorageState::Initialized;
}

} // crucible::gui

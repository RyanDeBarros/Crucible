#include <crucible/gui/storage/data_entry/int_data_entry.hpp>

#include <crucible/core/typing/storage.hpp>

#include <QSpinBox>
#include <QVBoxLayout>

namespace crucible::gui
{

IntDataEntry::IntDataEntry(QWidget* parent)
    : DataEntryWidget(Type::make_int(), parent)
{
    spin_box_ = new QSpinBox(this);
    spin_box_->setRange(std::numeric_limits<int>::min(), std::numeric_limits<int>::max());

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addWidget(spin_box_);
    layout->addStretch();
    
    connect(spin_box_, &QSpinBox::valueChanged, this, &DataEntryWidget::editingFinished);
}

reflector::box IntDataEntry::makePayload() const
{
    return reflector::make_box<core::typing::IntPayload>(spin_box_->value());
}

DataEntryWidget::StorageState IntDataEntry::storageState() const
{
    return StorageState::Initialized;
}

} // crucible::gui

#include <crucible/gui/storage/data_entry/float_data_entry.hpp>

#include <QDoubleSpinBox>

namespace crucible::gui
{

FloatDataEntry::FloatDataEntry(QWidget* parent)
    : DataEntryWidget(Type::make_float(), parent)
{
    spin_box_ = new QDoubleSpinBox(this);
    spin_box_->setRange(std::numeric_limits<float>::min(), std::numeric_limits<float>::max());
}

reflector::box FloatDataEntry::makePayload() const
{
    return reflector::make_box<core::typing::FloatPayload>(spin_box_->value());
}

} // crucible::gui

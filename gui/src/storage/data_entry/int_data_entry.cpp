#include <crucible/gui/storage/data_entry/int_data_entry.hpp>

#include <QSpinBox>

namespace crucible::gui
{

IntDataEntry::IntDataEntry(QWidget* parent)
    : DataEntryWidget(Type::make_int(), parent)
{
    spin_box_ = new QSpinBox(this);
    spin_box_->setRange(std::numeric_limits<int>::min(), std::numeric_limits<int>::max());
}

reflector::box IntDataEntry::makePayload() const
{
    return reflector::make_box<core::typing::IntPayload>(spin_box_->value());
}

} // crucible::gui

#include <crucible/gui/storage/data_entry/bool_data_entry.hpp>

#include <QCheckBox>

namespace crucible::gui
{

BoolDataEntry::BoolDataEntry(QWidget* parent)
    : DataEntryWidget(Type::make_bool(), parent)
{
    check_box_ = new QCheckBox(this);
}

reflector::box BoolDataEntry::makePayload() const
{
    return reflector::make_box<core::typing::BoolPayload>(check_box_->isChecked());
}

} // crucible::gui

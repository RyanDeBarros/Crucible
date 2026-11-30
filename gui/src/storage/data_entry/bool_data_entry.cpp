#include <crucible/gui/storage/data_entry/bool_data_entry.hpp>

namespace crucible::gui
{

BoolDataEntry::BoolDataEntry(QWidget* parent)
    : DataEntryWidget(Type::make_bool(), parent)
{
}

reflector::box BoolDataEntry::makePayload() const
{
    return {}; // TODO
}

} // crucible::gui

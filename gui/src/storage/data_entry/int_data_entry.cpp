#include <crucible/gui/storage/data_entry/int_data_entry.hpp>

namespace crucible::gui
{

IntDataEntry::IntDataEntry(QWidget* parent)
    : DataEntryWidget(Type::make_int(), parent)
{
}

reflector::box IntDataEntry::makePayload() const
{
    return {}; // TODO
}

} // crucible::gui

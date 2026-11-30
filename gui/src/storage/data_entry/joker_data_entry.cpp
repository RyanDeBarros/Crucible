#include <crucible/gui/storage/data_entry/joker_data_entry.hpp>

namespace crucible::gui
{

JokerDataEntry::JokerDataEntry(QWidget* parent)
    : DataEntryWidget(Type::make_joker(), parent)
{
}

reflector::box JokerDataEntry::makePayload() const
{
    return reflector::make_box<core::typing::JokerPayload>(); // TODO
}

} // crucible::gui

#include <crucible/gui/storage/data_entry/string_data_entry.hpp>

namespace crucible::gui
{

StringDataEntry::StringDataEntry(QWidget* parent)
    : DataEntryWidget(Type::make_string(), parent)
{
}

reflector::box StringDataEntry::makePayload() const
{
    return {}; // TODO
}

} // crucible::gui

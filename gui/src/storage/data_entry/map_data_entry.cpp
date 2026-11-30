#include <crucible/gui/storage/data_entry/map_data_entry.hpp>

namespace crucible::gui
{

MapDataEntry::MapDataEntry(const Type& key_type, const Type& value_type, QWidget* parent)
    : DataEntryWidget(Type::make_map(key_type, value_type), parent)
{
}

reflector::box MapDataEntry::makePayload() const
{
    return {}; // TODO
}

} // crucible::gui

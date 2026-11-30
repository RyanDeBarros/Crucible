#include <crucible/gui/storage/data_entry/list_data_entry.hpp>

namespace crucible::gui
{

ListDataEntry::ListDataEntry(const Type& element_type, QWidget* parent)
    : DataEntryWidget(Type::make_list(element_type), parent)
{
}

reflector::box ListDataEntry::makePayload() const
{
    return {}; // TODO
}

} // crucible::gui

#include <crucible/gui/storage/data_entry/set_data_entry.hpp>

namespace crucible::gui
{

SetDataEntry::SetDataEntry(const Type& element_type, QWidget* parent)
    : DataEntryWidget(Type::make_set(element_type), parent)
{
}

reflector::box SetDataEntry::makePayload() const
{
    return reflector::make_box<core::typing::SetPayload>(); // TODO
}

} // crucible::gui

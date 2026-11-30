#include <crucible/gui/storage/data_entry/pointer_data_entry.hpp>

namespace crucible::gui
{

PointerDataEntry::PointerDataEntry(const Type& underlying_type, QWidget* parent)
    : DataEntryWidget(Type::make_pointer(underlying_type), parent)
{
}

reflector::box PointerDataEntry::makePayload() const
{
    return reflector::make_box<core::typing::PointerPayload>(); // TODO
}

} // crucible::gui

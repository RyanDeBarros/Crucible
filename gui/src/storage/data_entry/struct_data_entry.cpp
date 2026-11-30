#include <crucible/gui/storage/data_entry/struct_data_entry.hpp>

namespace crucible::gui
{

StructDataEntry::StructDataEntry(UserInstance user, QWidget* parent)
    : DataEntryWidget(Type::make_struct(user), parent)
{
}

reflector::box StructDataEntry::makePayload() const
{
    // TODO
    return {};
}

} // crucible::gui

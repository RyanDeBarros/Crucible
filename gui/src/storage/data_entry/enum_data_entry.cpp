#include <crucible/gui/storage/data_entry/enum_data_entry.hpp>

namespace crucible::gui
{

EnumDataEntry::EnumDataEntry(UserInstance user, QWidget* parent)
    : DataEntryWidget(Type::make_enum(user), parent)
{
}

reflector::box EnumDataEntry::makePayload() const
{
    return {}; // TODO
}

} // crucible::gui

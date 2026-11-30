#include <crucible/gui/storage/data_entry/float_data_entry.hpp>

namespace crucible::gui
{

FloatDataEntry::FloatDataEntry(QWidget* parent)
    : DataEntryWidget(Type::make_float(), parent)
{
}

reflector::box FloatDataEntry::makePayload() const
{
    return {}; // TODO
}

} // crucible::gui

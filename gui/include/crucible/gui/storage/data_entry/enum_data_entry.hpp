#pragma once

#include <crucible/gui/storage/data_entry/data_entry_widget.hpp>

namespace crucible::gui
{

class EnumDataEntry
    : public DataEntryWidget
{
public:
    EnumDataEntry(UserInstance user, QWidget* parent = nullptr);

    reflector::box makePayload() const override;
};

} // crucible::gui

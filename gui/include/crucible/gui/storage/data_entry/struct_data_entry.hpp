#pragma once

#include <crucible/gui/storage/data_entry/data_entry_widget.hpp>

namespace crucible::gui
{

class StructDataEntry
    : public DataEntryWidget
{
public:
    StructDataEntry(UserInstance user, QWidget* parent = nullptr);

    reflector::box makePayload() const override;
};

} // crucible::gui

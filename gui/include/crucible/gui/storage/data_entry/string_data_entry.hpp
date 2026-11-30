#pragma once

#include <crucible/gui/storage/data_entry/data_entry_widget.hpp>

namespace crucible::gui
{

class StringDataEntry
    : public DataEntryWidget
{
public:
    StringDataEntry(QWidget* parent = nullptr);

    reflector::box makePayload() const override;
};

} // crucible::gui

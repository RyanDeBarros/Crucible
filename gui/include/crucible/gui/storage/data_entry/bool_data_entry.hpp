#pragma once

#include <crucible/gui/storage/data_entry/data_entry_widget.hpp>

namespace crucible::gui
{

class BoolDataEntry
    : public DataEntryWidget
{
public:
    BoolDataEntry(QWidget* parent = nullptr);

    reflector::box makePayload() const override;
};

} // crucible::gui

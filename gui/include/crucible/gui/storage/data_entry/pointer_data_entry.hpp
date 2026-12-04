#pragma once

#include <crucible/gui/storage/data_entry/data_entry_widget.hpp>

namespace crucible::gui
{

class PointerDataEntry
    : public DataEntryWidget
{
public:
    explicit PointerDataEntry(const Type& underlying_type, QWidget* parent = nullptr);

    reflector::box makePayload() const override;
};

} // crucible::gui

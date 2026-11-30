#pragma once

#include <crucible/gui/storage/data_entry/data_entry_widget.hpp>

namespace crucible::gui
{

class ListDataEntry
    : public DataEntryWidget
{
public:
    explicit ListDataEntry(const Type& element_type, QWidget* parent = nullptr);

    void fillLayout() override;
    reflector::box makePayload() const override;
};

} // crucible::gui

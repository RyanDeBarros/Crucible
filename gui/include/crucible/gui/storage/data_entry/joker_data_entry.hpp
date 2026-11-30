#pragma once

#include <crucible/gui/storage/data_entry/data_entry_widget.hpp>

namespace crucible::gui
{

class JokerDataEntry
    : public DataEntryWidget
{
public:
    explicit JokerDataEntry(QWidget* parent = nullptr);

    void fillLayout() override;
    reflector::box makePayload() const override;
};

} // crucible::gui

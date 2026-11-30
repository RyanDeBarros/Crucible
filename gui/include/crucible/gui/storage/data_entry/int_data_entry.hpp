#pragma once

#include <crucible/gui/storage/data_entry/data_entry_widget.hpp>

class QSpinBox;

namespace crucible::gui
{

class IntDataEntry
    : public DataEntryWidget
{
    QSpinBox* spin_box_ = nullptr;

public:
    IntDataEntry(QWidget* parent = nullptr);

    reflector::box makePayload() const override;
};

} // crucible::gui

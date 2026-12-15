#pragma once

#include <crucible/gui/storage/data_entry/data_entry_widget.hpp>

class QDoubleSpinBox;

namespace crucible::gui
{

class FloatDataEntry
    : public DataEntryWidget
{
    QDoubleSpinBox* spin_box_ = nullptr;

public:
    explicit FloatDataEntry(QWidget* parent = nullptr);

    reflector::box makePayload() const override;
    StorageState storageState() const override;
};

} // crucible::gui

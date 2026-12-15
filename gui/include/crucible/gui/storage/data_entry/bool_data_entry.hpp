#pragma once

#include <crucible/gui/storage/data_entry/data_entry_widget.hpp>

class QCheckBox;

namespace crucible::gui
{

class BoolDataEntry
    : public DataEntryWidget
{
    QCheckBox* check_box_ = nullptr;

public:
    explicit BoolDataEntry(QWidget* parent = nullptr);

    reflector::box makePayload() const override;
    StorageState storageState() const override;
};

} // crucible::gui

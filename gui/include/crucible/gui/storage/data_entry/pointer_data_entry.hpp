#pragma once

#include <crucible/gui/storage/data_entry/data_entry_widget.hpp>

class QComboBox;

namespace crucible::gui
{

class PointerDataEntry
    : public DataEntryWidget
{
    QComboBox* combo_box_ = nullptr;

public:
    explicit PointerDataEntry(const Type& underlying_type, QWidget* parent = nullptr);

    reflector::box makePayload() const override;
    StorageState storageState() const override;
};

} // crucible::gui

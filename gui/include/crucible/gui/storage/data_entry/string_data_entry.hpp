#pragma once

#include <crucible/gui/storage/data_entry/data_entry_widget.hpp>

class QLineEdit;

namespace crucible::gui
{

class StringDataEntry
    : public DataEntryWidget
{
    QLineEdit* line_edit_ = nullptr;

public:
    explicit StringDataEntry(QWidget* parent = nullptr);

    reflector::box makePayload() const override;
    StorageState storageState() const override;
};

} // crucible::gui

#pragma once

#include <crucible/gui/storage/data_entry/data_entry_widget.hpp>

class QCheckBox;
class QVBoxLayout;

namespace crucible::gui
{

class TypeSelector;

class JokerDataEntry
    : public DataEntryWidget
{
    TypeSelector* subtype_selector_ = nullptr;
    QCheckBox* null_check_ = nullptr;
    QVBoxLayout* subwidget_holder_ = nullptr;
    DataEntryWidget* subwidget_ = nullptr;

public:
    explicit JokerDataEntry(QWidget* parent = nullptr);

    reflector::box makePayload() const override;
    StorageState storageState() const override;
    bool isComplete() const override;

private:
    void nullCheckToggled(bool checked);
    void typeSelected();
    void onSetNull(bool null);
};

} // crucible::gui

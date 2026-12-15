#pragma once

#include <crucible/gui/storage/data_entry/data_entry_widget.hpp>

class QComboBox;

namespace crucible::gui
{

struct EnumObserver;

class EnumDataEntry
    : public DataEntryWidget
{
    friend struct EnumObserver;

    QComboBox* combo_box_ = nullptr;
    std::unique_ptr<EnumObserver> enum_observer_;

public:
    explicit EnumDataEntry(UserInstance user, QWidget* parent = nullptr);

    reflector::box makePayload() const override;
    StorageState storageState() const override;

private:
    void configureItems();
};

} // crucible::gui

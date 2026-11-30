#pragma once

#include <crucible/gui/storage/data_entry/data_entry_widget.hpp>

class QComboBox;

namespace crucible::gui
{

class EnumDataEntry
    : public DataEntryWidget
{
    QComboBox* combo_box_ = nullptr;

public:
    explicit EnumDataEntry(UserInstance user, QWidget* parent = nullptr);

    void fillLayout() override;
    reflector::box makePayload() const override;

private:
    void configureItems();
};

} // crucible::gui

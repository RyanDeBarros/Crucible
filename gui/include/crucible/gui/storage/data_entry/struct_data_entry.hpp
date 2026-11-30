#pragma once

#include <crucible/gui/storage/data_entry/data_entry_widget.hpp>

namespace crucible::gui
{

class StandardTree;

class StructDataEntry
    : public DataEntryWidget
{
    StandardTree* tree_;
    std::vector<DataEntryWidget*> field_widgets_;

public:
    explicit StructDataEntry(UserInstance user, QWidget* parent = nullptr);

    void fillLayout() override;
    reflector::box makePayload() const override;

private:
    void configureFields();
};

} // crucible::gui

#pragma once

#include <crucible/gui/storage/data_entry/data_entry_widget.hpp>

namespace crucible::gui
{

class StandardTree;

struct StructObserver;

class StructDataEntry
    : public DataEntryWidget
{
    friend struct StructObserver;

    StandardTree* tree_;
    std::vector<DataEntryWidget*> field_widgets_;
    std::unique_ptr<StructObserver> struct_observer_;

public:
    explicit StructDataEntry(UserInstance user, QWidget* parent = nullptr);

    reflector::box makePayload() const override;
    StorageState storageState() const override;

private:
    void configureFields();
};

} // crucible::gui

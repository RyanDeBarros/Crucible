#pragma once

#include <crucible/gui/storage/data_entry/data_entry_widget.hpp>

#include <crucible/gui/util/duplicate_tracker.hpp>

#include <external/reflector.hpp>

class QTreeWidgetItem;

namespace crucible::gui
{

class StandardTree;

class SetDataEntry
    : public DataEntryWidget
{
    StandardTree* tree_;
    std::vector<DataEntryWidget*> element_widgets_;
    DuplicateTracker<QTreeWidgetItem*, reflector::box> duplicates_;

public:
    explicit SetDataEntry(const Type& element_type, QWidget* parent = nullptr);

    reflector::box makePayload() const override;
    StorageState storageState() const override;
    bool isComplete() const override;

private:
    void newItem();
    void clearItems();
    void removeItem(QTreeWidgetItem* item);

    void syncDuplicates(const decltype(duplicates_)::Change& duplicate_change);
};

} // crucible::gui

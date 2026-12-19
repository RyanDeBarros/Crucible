#pragma once

#include <crucible/gui/storage/data_entry/data_entry_widget.hpp>

#include <crucible/gui/util/duplicate_tracker.hpp>

#include <external/reflector.hpp>

class QTreeWidgetItem;

namespace crucible::gui
{

class StandardTree;

class MapDataEntry
    : public DataEntryWidget
{
    StandardTree* tree_;
    std::vector<std::pair<DataEntryWidget*, DataEntryWidget*>> entry_widgets_;
    DuplicateTracker<QTreeWidgetItem*, reflector::box> duplicates_;

public:
    explicit MapDataEntry(const Type& key_type, const Type& value_type, QWidget* parent = nullptr);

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

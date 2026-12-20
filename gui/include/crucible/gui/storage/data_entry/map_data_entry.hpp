#pragma once

#include <crucible/gui/storage/data_entry/data_entry_widget.hpp>

#include <crucible/gui/util/duplicate_tracker.hpp>

#include <external/reflector.hpp>

class QTreeWidgetItem;

namespace crucible::core::typing
{

struct MapPayload;

} // crucible::core::typing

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
    void setData(StorageState state, const reflector::box& payload) override;
    bool isComplete() const override;

    void setData(StorageState state, const core::typing::MapPayload& payload);

private:
    void newItem();
    void clearItems();
    void removeItem(QTreeWidgetItem* item);
    void popItem();

    void syncDuplicates(const decltype(duplicates_)::Change& duplicate_change);
};

namespace detail
{

template<>
struct DataEntryExtension<core::typing::MapPayload>
{
    using Widget = MapDataEntry;
};

} // detail

} // crucible::gui

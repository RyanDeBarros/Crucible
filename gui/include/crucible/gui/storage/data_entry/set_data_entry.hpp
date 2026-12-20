#pragma once

#include <crucible/gui/storage/data_entry/data_entry_widget.hpp>

#include <crucible/gui/util/duplicate_tracker.hpp>

#include <external/reflector.hpp>

class QTreeWidgetItem;

namespace crucible::core::typing
{

struct SetPayload;

} // crucible::core::typing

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
    void setData(StorageState state, const reflector::box& payload) override;
    bool isComplete() const override;

    void setData(StorageState state, const core::typing::SetPayload& payload);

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
struct DataEntryExtension<core::typing::SetPayload>
{
    using Widget = SetDataEntry;
};

} // detail

} // crucible::gui

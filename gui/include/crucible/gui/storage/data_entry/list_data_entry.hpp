#pragma once

#include <crucible/gui/storage/data_entry/data_entry_widget.hpp>

class QTreeWidgetItem;

namespace crucible::core::typing
{

struct ListPayload;

} // crucible::core::typing

namespace crucible::gui
{

class StandardTree;

class ListDataEntry
    : public DataEntryWidget
{
    StandardTree* tree_;
    std::vector<DataEntryWidget*> element_widgets_;

public:
    explicit ListDataEntry(const Type& element_type, QWidget* parent = nullptr);

    reflector::box makePayload() const override;
    void setData(StorageState state, const reflector::box& payload) override;
    bool isComplete() const override;

    void setData(StorageState state, const core::typing::ListPayload& payload);

private:
    void newItem();
    void clearItems();
    void removeItem(QTreeWidgetItem* item);
    void popItem();
};

namespace detail
{

template<>
struct DataEntryExtension<core::typing::ListPayload>
{
    using Widget = ListDataEntry;
};

} // detail

} // crucible::gui

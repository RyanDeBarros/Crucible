#pragma once

#include <crucible/gui/storage/data_entry/data_entry_widget.hpp>

class QTreeWidgetItem;

namespace crucible::gui
{

class StandardTree;

class SetDataEntry
    : public DataEntryWidget
{
    StandardTree* tree_;
    std::vector<DataEntryWidget*> element_widgets_;

public:
    explicit SetDataEntry(const Type& element_type, QWidget* parent = nullptr);

    reflector::box makePayload() const override;

private:
    void newItem();
    void clearItems();
    void removeItem(QTreeWidgetItem* item);

    void checkDuplicates();
};

} // crucible::gui

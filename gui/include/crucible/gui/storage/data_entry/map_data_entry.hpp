#pragma once

#include <crucible/gui/storage/data_entry/data_entry_widget.hpp>

namespace crucible::gui
{

class MapDataEntry
    : public DataEntryWidget
{
public:
    explicit MapDataEntry(const Type& key_type, const Type& value_type, QWidget* parent = nullptr);

    reflector::box makePayload() const override;
    StorageState storageState() const override;
};

} // crucible::gui

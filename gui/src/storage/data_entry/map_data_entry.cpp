#include <crucible/gui/storage/data_entry/map_data_entry.hpp>

#include <QVBoxLayout>

namespace crucible::gui
{

MapDataEntry::MapDataEntry(const Type& key_type, const Type& value_type, QWidget* parent)
    : DataEntryWidget(Type::make_map(key_type, value_type), parent)
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    // TODO
    //layout->addWidget();
    layout->addStretch();
    
    // TODO connect editingFinished
}

reflector::box MapDataEntry::makePayload() const
{
    return reflector::make_box<core::typing::MapPayload>(); // TODO
}

DataEntryWidget::StorageState MapDataEntry::storageState() const
{
    return StorageState::Initialized;
}

} // crucible::gui

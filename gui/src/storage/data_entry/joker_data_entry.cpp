#include <crucible/gui/storage/data_entry/joker_data_entry.hpp>

#include <QVBoxLayout>

namespace crucible::gui
{

JokerDataEntry::JokerDataEntry(QWidget* parent)
    : DataEntryWidget(Type::make_joker(), parent)
{
    // TODO type selector for data init (without joker) - or choose null. Make null a checkable option in other data entries as well.

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    // TODO
    //layout->addWidget();
    layout->addStretch();

    // TODO connect editingFinished
}

reflector::box JokerDataEntry::makePayload() const
{
    return reflector::make_box<core::typing::JokerPayload>(); // TODO
}

DataEntryWidget::StorageState JokerDataEntry::storageState() const
{
    return StorageState::Initialized;
}

} // crucible::gui

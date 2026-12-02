#include <crucible/gui/storage/data_entry/joker_data_entry.hpp>

#include <QVBoxLayout>

namespace crucible::gui
{

JokerDataEntry::JokerDataEntry(QWidget* parent)
    : DataEntryWidget(Type::make_joker(), parent)
{
}

void JokerDataEntry::fillLayout()
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    // TODO
    //layout->addWidget();
    layout->addStretch();
}

reflector::box JokerDataEntry::makePayload() const
{
    return reflector::make_box<core::typing::JokerPayload>(); // TODO
}

} // crucible::gui

#include <crucible/gui/storage/data_entry/set_data_entry.hpp>

#include <QVBoxLayout>

namespace crucible::gui
{

SetDataEntry::SetDataEntry(const Type& element_type, QWidget* parent)
    : DataEntryWidget(Type::make_set(element_type), parent)
{
}

void SetDataEntry::fillLayout()
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    // TODO
    //layout->addWidget();
    layout->addStretch();
}

reflector::box SetDataEntry::makePayload() const
{
    return reflector::make_box<core::typing::SetPayload>(); // TODO
}

} // crucible::gui

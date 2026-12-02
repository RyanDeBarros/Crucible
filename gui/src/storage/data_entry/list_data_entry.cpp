#include <crucible/gui/storage/data_entry/list_data_entry.hpp>

#include <QVBoxLayout>

namespace crucible::gui
{

ListDataEntry::ListDataEntry(const Type& element_type, QWidget* parent)
    : DataEntryWidget(Type::make_list(element_type), parent)
{
}

void ListDataEntry::fillLayout()
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    // TODO
    //layout->addWidget();
    layout->addStretch();
}

reflector::box ListDataEntry::makePayload() const
{
    return reflector::make_box<core::typing::ListPayload>(); // TODO
}

} // crucible::gui

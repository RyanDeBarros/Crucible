#include <crucible/gui/storage/data_entry/pointer_data_entry.hpp>

#include <QVBoxLayout>

namespace crucible::gui
{

PointerDataEntry::PointerDataEntry(const Type& underlying_type, QWidget* parent)
    : DataEntryWidget(Type::make_pointer(underlying_type), parent)
{
}

void PointerDataEntry::fillLayout()
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    // TODO
    //layout->addWidget();
    layout->addStretch();
}

reflector::box PointerDataEntry::makePayload() const
{
    return reflector::make_box<core::typing::PointerPayload>(); // TODO
}

} // crucible::gui

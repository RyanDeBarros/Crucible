#include <crucible/gui/storage/data_entry/bool_data_entry.hpp>

#include <QCheckBox>
#include <QVBoxLayout>

namespace crucible::gui
{

BoolDataEntry::BoolDataEntry(QWidget* parent)
    : DataEntryWidget(Type::make_bool(), parent)
{
    check_box_ = new QCheckBox(tr("Value"), this);
}

void BoolDataEntry::fillLayout()
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addWidget(check_box_);
    layout->addStretch();
}

reflector::box BoolDataEntry::makePayload() const
{
    return reflector::make_box<core::typing::BoolPayload>(check_box_->isChecked());
}

} // crucible::gui

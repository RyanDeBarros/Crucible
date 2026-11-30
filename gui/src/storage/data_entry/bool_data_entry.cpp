#include <crucible/gui/storage/data_entry/bool_data_entry.hpp>

#include <QCheckBox>
#include <QVBoxLayout>

namespace crucible::gui
{

BoolDataEntry::BoolDataEntry(QWidget* parent)
    : DataEntryWidget(Type::make_bool(), parent)
{
    check_box_ = new QCheckBox(tr("(Bool)"), this); // TODO type (suffixes) on other data entries
}

void BoolDataEntry::fillLayout()
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addWidget(check_box_);
}

reflector::box BoolDataEntry::makePayload() const
{
    return reflector::make_box<core::typing::BoolPayload>(check_box_->isChecked());
}

} // crucible::gui

#include <crucible/gui/storage/data_entry/bool_data_entry.hpp>

#include <crucible/gui/util/logger_include.hpp>

#include <crucible/core/typing/payloads.hpp>

#include <QCheckBox>
#include <QVBoxLayout>

#include <generated/strings.h>

namespace crucible::gui
{

BoolDataEntry::BoolDataEntry(QWidget* parent)
    : DataEntryWidget(Type::make_bool(), parent)
{
    check_box_ = new QCheckBox(en::Value(), this);

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addWidget(check_box_);
    layout->addStretch();

    connect(check_box_, &QCheckBox::checkStateChanged, this, &DataEntryWidget::editingFinished);
}

reflector::box BoolDataEntry::makePayload() const
{
    return reflector::make_box<core::typing::BoolPayload>(check_box_->isChecked());
}

void BoolDataEntry::setData(StorageState state, const reflector::box& payload)
{
    if (auto* pld = payload.as<core::typing::BoolPayload>())
        setData(state, *pld);
    else // TODO wrapper that overrides operator<<() that will call tr("...").toStdString() to be declared in core (virtual) and extended in gui. core behaviour is to duplicate string
        LOG.error(kModules) << "Cannot pass non-bool payload to bool data entry";
}

void BoolDataEntry::setData(StorageState state, const core::typing::BoolPayload& payload)
{
    QSignalBlocker blocker(this);
    check_box_->setChecked(payload.value);
}

} // crucible::gui

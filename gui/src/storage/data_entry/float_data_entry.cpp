#include <crucible/gui/storage/data_entry/float_data_entry.hpp>

#include <crucible/gui/util/logger_include.hpp>

#include <crucible/core/typing/payloads.hpp>

#include <QDoubleSpinBox>
#include <QVBoxLayout>

namespace crucible::gui
{

FloatDataEntry::FloatDataEntry(QWidget* parent)
    : DataEntryWidget(Type::make_float(), parent)
{
    spin_box_ = new QDoubleSpinBox(this);
    spin_box_->setRange(std::numeric_limits<float>::min(), std::numeric_limits<float>::max());

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addWidget(spin_box_);
    layout->addStretch();

    connect(spin_box_, &QDoubleSpinBox::valueChanged, this, &DataEntryWidget::editingFinished);
}

reflector::box FloatDataEntry::makePayload() const
{
    return reflector::make_box<core::typing::FloatPayload>(spin_box_->value());
}

void FloatDataEntry::setData(StorageState state, const reflector::box& payload)
{
    if (auto* pld = payload.as<core::typing::FloatPayload>())
        setData(state, *pld);
    else
        LOG.error(kModules) << "Cannot pass non-float payload to float data entry";
}

void FloatDataEntry::setData(StorageState state, const core::typing::FloatPayload& payload)
{
    QSignalBlocker blocker(this);
    spin_box_->setValue(payload.value);
}

} // crucible::gui

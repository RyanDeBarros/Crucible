#include <crucible/gui/storage/data_entry/joker_data_entry.hpp>

#include <crucible/gui/storage/type_selector/type_selector.hpp>

#include <crucible/gui/util/layout_helpers.hpp>
#include <crucible/gui/util/logger_include.hpp>

#include <crucible/core/typing/payloads.hpp>

#include <QCheckBox>
#include <QHBoxLayout>
#include <QVBoxLayout>

#include <generated/strings.h>

namespace crucible::gui
{

JokerDataEntry::JokerDataEntry(QWidget* parent)
    : DataEntryWidget(Type::make_joker(), parent)
{
    auto* layout = new QVBoxLayout(this);

    auto* header = new QHBoxLayout();

    null_check_ = new QCheckBox(en::Null());
    header->addWidget(null_check_);
    connect(null_check_, &QCheckBox::toggled, this, &JokerDataEntry::nullCheckToggled);

    subtype_selector_ = new TypeSelector({ .filter = [](const core::typing::Simplex& simplex) {
        return simplex.kind != core::typing::Kind::Joker;
    } });
    connect(subtype_selector_, &TypeSelector::editingFinished, this, &JokerDataEntry::typeSelected);
    header->addWidget(subtype_selector_);

    header->addStretch();

    layout->addLayout(header);

    addSeparator(*layout);

    subwidget_holder_ = new QVBoxLayout();
    subwidget_holder_->setContentsMargins(0, 0, 0, 0);
    subwidget_holder_->setSpacing(0);

    layout->addLayout(subwidget_holder_);

    layout->addStretch();
}

reflector::box JokerDataEntry::makePayload() const
{
    if (!null_check_->isChecked())
    {
        if (auto subtype = subtype_selector_->type().toType(); subtype && subwidget_)
        {
            return reflector::make_box<core::typing::JokerPayload>(
                Storage::make_initialized(*subtype, subwidget_->makePayload()));
        }
    }

    throw std::runtime_error("Joker payload is incomplete when trying to make payload");
}

void JokerDataEntry::setData(StorageState state, const reflector::box& payload)
{
    if (auto* pld = payload.as<core::typing::JokerPayload>())
        setData(state, *pld);
    else
        LOG.error(kModules) << "Cannot pass non-joker payload to joker data entry";
}

DataEntryWidget::StorageState JokerDataEntry::storageState() const
{
    return null_check_->isChecked() ? StorageState::Null : StorageState::Initialized;
}

bool JokerDataEntry::isComplete() const
{
    return subwidget_ != nullptr && subwidget_->isComplete();
}

void JokerDataEntry::setData(StorageState state, const core::typing::JokerPayload& payload)
{
    QSignalBlocker blocker(this);

    null_check_->setChecked(state == StorageState::Null);
    subtype_selector_->setType(state != StorageState::Null ? payload.value.type() : OptType{});
    typeSelected();

    if (subwidget_)
        subwidget_->setData(payload.value.state(), payload.value.payload());
}

void JokerDataEntry::nullCheckToggled(bool checked)
{
    onSetNull(checked);
    Q_EMIT editingFinished();
}

void JokerDataEntry::typeSelected()
{
    if (auto type = subtype_selector_->type().toType())
    {
        if (subwidget_)
        {
            subwidget_holder_->removeWidget(subwidget_);
            delete subwidget_;
        }

        subwidget_ = DataEntryWidget::makeNew(*type);
        connect(subwidget_, &DataEntryWidget::editingFinished, this, &DataEntryWidget::editingFinished);
        subwidget_holder_->addWidget(subwidget_);
        onSetNull(null_check_->isChecked());
    }

    Q_EMIT editingFinished();
}

void JokerDataEntry::onSetNull(bool null)
{
    if (subwidget_)
    {
        if (null)
            subwidget_->hide();
        else
            subwidget_->show();
    }

    subtype_selector_->setDisabled(null);
}

} // crucible::gui

#include <crucible/gui/storage/data_entry/pointer_data_entry.hpp>

#include <crucible/gui/util/logger_include.hpp>
#include <crucible/gui/util/repr.hpp>

#include <crucible/core/modules/module_registry.hpp>

#include <crucible/core/typing/payloads.hpp>

#include <QComboBox>
#include <QVBoxLayout>

namespace crucible::gui
{

constexpr auto kAddressRole = Qt::UserRole;

PointerDataEntry::PointerDataEntry(const Type& underlying_type, QWidget* parent)
    : DataEntryWidget(Type::make_pointer(underlying_type), parent)
{
    combo_box_ = new QComboBox(this);

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addWidget(combo_box_);
    layout->addStretch();

    connect(combo_box_, &QComboBox::currentTextChanged, this, &DataEntryWidget::editingFinished);

    {
        QSignalBlocker blocker(combo_box_);
        combo_box_->clear();

        combo_box_->addItem(QStringLiteral("%1 (null)").arg(hexToString(core::modules::ModuleId{})));
        combo_box_->setItemData(0, core::modules::ModuleId{}, kAddressRole);

        auto lock = core::modules::gModuleRegistry.read();
        auto subtype = type().underlying(0);
        for (const auto& [handle, module] : lock().range())
        {
            if (module.storage.type() != subtype)
                continue;

            const size_t i = combo_box_->count();
            combo_box_->addItem(QStringLiteral("%1 (%2)")
                .arg(hexToString(module.address), QString::fromStdString(module.metadata.name)));
            combo_box_->setItemData(i, module.address, kAddressRole);
        }
    }
}

reflector::box PointerDataEntry::makePayload() const
{
    return reflector::make_box<core::typing::PointerPayload>(
        core::modules::ModuleId(combo_box_->currentData(kAddressRole).toInt()));
}

void PointerDataEntry::setData(StorageState state, const reflector::box& payload)
{
    if (auto* pld = payload.as<core::typing::PointerPayload>())
        setData(state, *pld);
    else
        LOG.error(kModules) << "Cannot pass non-pointer payload to pointer data entry";
}

void PointerDataEntry::setData(StorageState state, const core::typing::PointerPayload& payload)
{
    if (core::modules::gModuleRegistry.read()().module_type(payload.value) != type().underlying(0))
    {
        LOG.error(kModules) << "Cannot pass pointer payload to pointer data entry with different underlying types";
        return;
    }

    QSignalBlocker blocker(this);
    for (size_t i = 0; i < combo_box_->count(); ++i)
    {
        if (combo_box_->itemData(i, kAddressRole).toInt() == payload.value)
        {
            combo_box_->setCurrentIndex(i);
            return;
        }
    }

    combo_box_->setCurrentIndex(0);
    LOG.error(kModules) << "Cannot find pointer payload in pointer data entry combo list";
}

} // crucible::gui

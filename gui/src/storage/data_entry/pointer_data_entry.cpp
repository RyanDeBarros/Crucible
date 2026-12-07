#include <crucible/gui/storage/data_entry/pointer_data_entry.hpp>

#include <crucible/core/modules/module_registry.hpp>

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

        auto lock = core::modules::gModuleRegistry.read();
        for (const auto& [handle, module] : lock().range())
        {
            const size_t i = combo_box_->count();

            // TODO utility for formatting of ids
            combo_box_->addItem(
                QStringLiteral("%1 (%2)").arg(
                    QString::fromStdString(std::format("0x{:08X}", module.address)),
                    module.metadata.name));

            combo_box_->setItemData(i, module.address, kAddressRole);
        }
    }
}

reflector::box PointerDataEntry::makePayload() const
{
    return reflector::make_box<core::typing::PointerPayload>(
        core::modules::ModuleId(combo_box_->currentData(kAddressRole).toInt()));
}

} // crucible::gui

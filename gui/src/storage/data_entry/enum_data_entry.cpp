#include <crucible/gui/storage/data_entry/enum_data_entry.hpp>

#include <crucible/core/typing/user_registries.hpp>

#include <QComboBox>
#include <QVBoxLayout>

namespace crucible::gui
{

EnumDataEntry::EnumDataEntry(UserInstance user, QWidget* parent)
    : DataEntryWidget(Type::make_enum(user), parent)
{
    combo_box_ = new QComboBox(this);

    // TODO call on enum change - observer system on Registry
    configureItems();
}

void EnumDataEntry::fillLayout()
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addWidget(combo_box_);
    layout->addStretch();
}

reflector::box EnumDataEntry::makePayload() const
{
    return reflector::make_box<core::typing::EnumPayload>(combo_box_->currentIndex());
}

void EnumDataEntry::configureItems()
{
    QStringList items;
    
    {
        auto lock = core::typing::gEnumRegistry.read();
        auto user = type().simplex().user;
        items.resize(lock().enum_count(user));
        for (size_t i = 0; i < items.size(); ++i)
            items[i] = QString::fromStdString(lock().enum_name(user, i));
    }

    combo_box_->clear();
    combo_box_->addItems(items);
}

} // crucible::gui

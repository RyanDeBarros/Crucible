#include <crucible/gui/storage/data_entry/enum_data_entry.hpp>

#include <crucible/core/typing/storage.hpp>
#include <crucible/core/typing/enum_registry.hpp>

#include <QComboBox>
#include <QVBoxLayout>

namespace crucible::gui
{

struct EnumObserver
    : public core::RegistryElementObserver<core::typing::EnumRegistry>
{
    using Super = core::RegistryElementObserver<core::typing::EnumRegistry>;

    EnumDataEntry& data_entry;

    EnumObserver(EnumDataEntry& data_entry)
        : Super(core::typing::gEnumRegistry.write()())
        , data_entry(data_entry)
    {
    }

    void on_modify(Handle handle, const Element& modified) override
    {
        data_entry.configureItems();
    }
};

EnumDataEntry::EnumDataEntry(UserInstance user, QWidget* parent)
    : DataEntryWidget(Type::make_enum(user), parent)
{
    combo_box_ = new QComboBox(this);

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addWidget(combo_box_);
    layout->addStretch();

    connect(combo_box_, &QComboBox::currentTextChanged, this, &DataEntryWidget::editingFinished);

    enum_observer_ = std::make_unique<EnumObserver>(*this);
    configureItems();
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

DataEntryWidget::StorageState EnumDataEntry::storageState() const
{
    return StorageState::Initialized;
}

} // crucible::gui

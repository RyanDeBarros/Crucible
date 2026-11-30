#include <crucible/gui/storage/data_entry/struct_data_entry.hpp>

#include <crucible/gui/util/standard_tree.hpp>

#include <crucible/core/typing/user_registries.hpp>

#include <QTreeWidgetItem>
#include <QVBoxLayout>

namespace crucible::gui
{

StructDataEntry::StructDataEntry(UserInstance user, QWidget* parent)
    : DataEntryWidget(Type::make_struct(user), parent)
{
    tree_ = new StandardTree({ .show_hover = false }, this);

    // TODO call on struct change - observer system on Registry
    configureFields();
}

void StructDataEntry::fillLayout()
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addWidget(tree_);
}

reflector::box StructDataEntry::makePayload() const
{
    std::vector<reflector::box> fields;

    fields.reserve(field_widgets_.size());
    for (auto* widget : field_widgets_)
        fields.push_back(widget->makePayload());

    return reflector::make_box<core::typing::StructPayload>(std::move(fields));
}

void StructDataEntry::configureFields()
{
    QVector<QPair<std::string, Type>> fields;

    {
        static const auto& reg = core::typing::gStructRegistry;

        auto lock = reg.lock();
        auto user = type().simplex().user;
        fields.reserve(reg.struct_field_count(lock, user));
        for (size_t i = 0; i < fields.capacity(); ++i)
            fields.push_back(qMakePair(reg.struct_field_name(lock, user, i), reg.struct_field_type(lock, user, i)));
    }

    tree_->clear();
    field_widgets_.clear();
    for (const auto& [name, type] : fields)
    {
        auto* category = tree_->newCategory(QString::fromStdString(name));
        auto* widget = DataEntryWidget::makeNew(type);
        widget->fillLayout();
        tree_->setItemWidget(new QTreeWidgetItem(category), 0, widget);
        field_widgets_.push_back(widget);
    }
}

} // crucible::gui

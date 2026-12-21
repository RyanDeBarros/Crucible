#include <crucible/gui/storage/data_entry/struct_data_entry.hpp>

#include <crucible/gui/util/layout_helpers.hpp>
#include <crucible/gui/util/logger_include.hpp>
#include <crucible/gui/util/standard_tree.hpp>

#include <crucible/core/typing/payloads.hpp>
#include <crucible/core/typing/struct_registry.hpp>

#include <QPushButton>
#include <QTreeWidgetItem>
#include <QVBoxLayout>

#include <generated/strings.h>

namespace crucible::gui
{

struct StructObserver
    : public core::RegistryElementObserver<core::typing::StructRegistry>
{
    using Super = core::RegistryElementObserver<core::typing::StructRegistry>;

    StructDataEntry& data_entry;

    StructObserver(StructDataEntry& data_entry)
        : Super(core::typing::gStructRegistry.write()())
        , data_entry(data_entry)
    {
    }

    void on_modify(Handle handle, const Element& modified) override
    {
        data_entry.configureFields();
    }
};

StructDataEntry::StructDataEntry(UserInstance user, QWidget* parent)
    : DataEntryWidget(Type::make_struct(user), parent)
{
    tree_ = new StandardTree({ .show_hover = false }, this);

    struct_observer_ = std::make_unique<StructObserver>(*this);
    configureFields();

    auto* layout = new QHBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addWidget(tree_, 1);

    addSeparator(*layout);

    auto* controls = new QVBoxLayout();

    auto* expand_all = new QPushButton(loadIcon(Icon::ExpandAll), en::ExpandAll());
    expand_all->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    connect(expand_all, &QPushButton::clicked, tree_, &StandardTree::expandAll);
    controls->addWidget(expand_all);

    auto* collapse_all = new QPushButton(loadIcon(Icon::CollapseAll), en::CollapseAll());
    collapse_all->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    connect(collapse_all, &QPushButton::clicked, tree_, &StandardTree::collapseAll);
    controls->addWidget(collapse_all);

    controls->addStretch();

    layout->addLayout(controls);
}

reflector::box StructDataEntry::makePayload() const
{
    std::vector<reflector::box> fields;

    fields.reserve(field_widgets_.size());
    for (auto* widget : field_widgets_)
        fields.push_back(widget->makePayload());

    return reflector::make_box<core::typing::StructPayload>(std::move(fields));
}

void StructDataEntry::setData(StorageState state, const reflector::box& payload)
{
    if (auto* pld = payload.as<core::typing::StructPayload>())
        setData(state, *pld);
    else
        LOG.error(kModules) << "Cannot pass non-struct payload to struct data entry";
}

void StructDataEntry::setData(StorageState state, const core::typing::StructPayload& payload)
{
    if (field_widgets_.size() != payload.value.size())
    {
        LOG.error(kModules) << "Cannot pass struct payload to struct data entry with different number of fields";
        return;
    }

    for (size_t i = 0; i < field_widgets_.size(); ++i)
        field_widgets_[i]->setData(StorageState::Initialized, payload.value[i]);
}

void StructDataEntry::configureFields()
{
    QVector<QPair<std::string, Type>> fields;

    {
        auto lock = core::typing::gStructRegistry.read();
        auto user = type().simplex().user;
        fields.reserve(lock().struct_field_count(user));
        for (size_t i = 0; i < fields.capacity(); ++i)
            fields.push_back(qMakePair(lock().struct_field_name(user, i), lock().struct_field_type(user, i)));
    }

    tree_->clear();
    field_widgets_.clear();
    for (const auto& [name, type] : fields)
    {
        auto* category = tree_->newCategory(QString::fromStdString(name));
        auto* widget = DataEntryWidget::makeNew(type);
        tree_->setItemWidget(new QTreeWidgetItem(category), 0, widget);
        field_widgets_.push_back(widget);
        connect(widget, &DataEntryWidget::editingFinished, this, &DataEntryWidget::editingFinished);
    }
}

} // crucible::gui

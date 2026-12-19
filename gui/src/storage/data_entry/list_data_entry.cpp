#include <crucible/gui/storage/data_entry/list_data_entry.hpp>

#include <crucible/gui/util/standard_tree.hpp>
#include <crucible/gui/util/layout_helpers.hpp>

#include <crucible/core/typing/storage.hpp>

#include <QHBoxLayout>
#include <QPushButton>
#include <QToolButton>
#include <QTreeWidgetItem>
#include <QVBoxLayout>

#include <generated/strings.h>

namespace crucible::gui
{

ListDataEntry::ListDataEntry(const Type& element_type, QWidget* parent)
    : DataEntryWidget(Type::make_list(element_type), parent)
{
    tree_ = new StandardTree({ .show_hover = false });
    tree_->setAlternatingRowColors(true);

    auto* layout = new QHBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);

    layout->addWidget(tree_, 1);
    
    addSeparator(*layout);

    auto* controls = new QVBoxLayout();

    auto* new_item = new QPushButton(loadIcon(Icon::Plus), en::NewItem());
    new_item->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    connect(new_item, &QPushButton::clicked, this, &ListDataEntry::newItem);
    controls->addWidget(new_item);

    auto* delete_all = new QPushButton(loadIcon(Icon::DeleteAll), en::DeleteAll());
    delete_all->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    connect(delete_all, &QPushButton::clicked, this, &ListDataEntry::clearItems);
    controls->addWidget(delete_all);

    controls->addStretch();

    layout->addLayout(controls);
}

reflector::box ListDataEntry::makePayload() const
{
#define MAKE_PAYLOAD(Payload) \
        std::vector<Payload> list; \
        for (auto* widget : element_widgets_) \
            list.push_back(std::move(*widget->makePayload().as<Payload>())); \
        return reflector::make_box<core::typing::ListPayload>(std::move(list)); \

    CRUCIBLE_CORE_TYPING_PAYLOAD_SWITCH(type().underlying(0).simplex().kind, MAKE_PAYLOAD);
    throw std::runtime_error("Unsupported type");

#undef MAKE_PAYLOAD
}

DataEntryWidget::StorageState ListDataEntry::storageState() const
{
    return StorageState::Initialized;
}

bool ListDataEntry::isComplete() const
{
    // TODO optimize: early return true if no joker anywhere in template types

    for (auto* element : element_widgets_)
    {
        if (!element->isComplete())
            return false;
    }

    return true;
}

void ListDataEntry::newItem()
{
    QToolButton* delete_item = nullptr;
    auto* category = tree_->newCategory(
        QString::number(element_widgets_.size()),
        {
            .inline_buttons = {
                {
                    .icon = Icon::Delete,
                    .button = &delete_item,
                    .tooltip = en::DeleteItem()
                }
            }
        });

    auto* widget = DataEntryWidget::makeNew(type().underlying(0));
    tree_->setItemWidget(new QTreeWidgetItem(category), 0, widget);
    element_widgets_.push_back(widget);

    connect(delete_item, &QToolButton::clicked, this, [this, category]() { removeItem(category); });
    connect(widget, &DataEntryWidget::editingFinished, this, &DataEntryWidget::editingFinished);

    Q_EMIT editingFinished();
}

void ListDataEntry::clearItems()
{
    tree_->clear();
    element_widgets_.clear();

    Q_EMIT editingFinished();
}

void ListDataEntry::removeItem(QTreeWidgetItem* item)
{
    const size_t row = tree_->indexFromItem(item).row();
    element_widgets_.erase(element_widgets_.begin() + row);
    delete item;

    for (size_t i = row; i < tree_->topLevelItemCount(); ++i)
        tree_->topLevelItem(i)->setText(0, QString::number(i));

    Q_EMIT editingFinished();
}

} // crucible::gui

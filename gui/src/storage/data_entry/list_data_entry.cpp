#include <crucible/gui/storage/data_entry/list_data_entry.hpp>

#include <crucible/gui/storage/data_entry/data_entry_include.hpp>

#include <crucible/gui/util/standard_tree.hpp>
#include <crucible/gui/util/layout_helpers.hpp>
#include <crucible/gui/util/logger_include.hpp>

#include <crucible/core/typing/payloads.hpp>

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

    addSeparator(*controls);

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

template<typename Payload>
static reflector::box makePayloadImpl(const std::vector<DataEntryWidget*>& element_widgets)
{
    std::vector<Payload> list;
    for (auto* widget : element_widgets)
        list.push_back(std::move(*widget->makePayload().as<Payload>()));
    return reflector::make_box<core::typing::ListPayload>(std::move(list));
}

reflector::box ListDataEntry::makePayload() const
{
#define MAKE_PAYLOAD(Payload) return makePayloadImpl<Payload>(element_widgets_);
    CRUCIBLE_CORE_TYPING_PAYLOAD_SWITCH(type().underlying(0).simplex().kind, MAKE_PAYLOAD);
#undef MAKE_PAYLOAD

    throw std::runtime_error("Unsupported type");
}

void ListDataEntry::setData(StorageState state, const reflector::box& payload)
{
    if (auto* pld = payload.as<core::typing::ListPayload>())
        setData(state, *pld);
    else
        LOG.error(kModules) << "Cannot pass non-list payload to list data entry";
}

bool ListDataEntry::isComplete() const
{
    if (!type().has_type_descendant(Type::make_joker()))
        return true;

    for (auto* element : element_widgets_)
    {
        if (!element->isComplete())
            return false;
    }

    return true;
}

template<typename Payload>
static void setDataImpl(
    const core::typing::ListPayload& payload,
    std::vector<DataEntryWidget*>& element_widgets,
    ListDataEntry& data_entry,
    void (ListDataEntry::* pop_item)(),
    void (ListDataEntry::* new_item)())
{
    auto* list = payload.value.as<std::vector<Payload>>();
    if (!list)
    {
        LOG.error(kModules) << "List data entry subtype does not match list payload subtype";
        return;
    }

    if (element_widgets.size() > list->size())
    {
        while (element_widgets.size() > list->size())
            (data_entry.*pop_item)();
    }
    else if (element_widgets.size() < list->size())
    {
        while (element_widgets.size() < list->size())
            (data_entry.*new_item)();
    }

    for (size_t i = 0; i < element_widgets.size(); ++i)
    {
        static_cast<DataEntryExtension<Payload>*>(element_widgets[i])->setData(
            core::typing::StorageState::Initialized, (*list)[i]);
    }
}

void ListDataEntry::setData(StorageState state, const core::typing::ListPayload& payload)
{
    QSignalBlocker blocker(this);

#define SET_DATA(Payload) setDataImpl<Payload>( \
            payload, \
            element_widgets_, \
            *this, \
            &ListDataEntry::popItem, \
            &ListDataEntry::newItem);

    CRUCIBLE_CORE_TYPING_PAYLOAD_SWITCH(type().underlying(0).simplex().kind, SET_DATA)
#undef SET_DATA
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

void ListDataEntry::popItem()
{
    const int row = tree_->topLevelItemCount() - 1;
    if (row < 0)
        return;

    QTreeWidgetItem* item = tree_->takeTopLevelItem(row);
    element_widgets_.erase(element_widgets_.begin() + row);
    delete item;

    Q_EMIT editingFinished();
}

} // crucible::gui

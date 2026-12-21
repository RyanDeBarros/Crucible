#include <crucible/gui/storage/data_entry/set_data_entry.hpp>

#include <crucible/gui/storage/data_entry/data_entry_include.hpp>

#include <crucible/gui/util/colors.hpp>
#include <crucible/gui/util/layout_helpers.hpp>
#include <crucible/gui/util/logger_include.hpp>
#include <crucible/gui/util/standard_tree.hpp>

#include <crucible/core/typing/payloads.hpp>

#include <QHBoxLayout>
#include <QPushButton>
#include <QToolButton>
#include <QTreeWidgetItem>
#include <QVBoxLayout>

#include <generated/strings.h>

namespace crucible::gui
{

SetDataEntry::SetDataEntry(const Type& element_type, QWidget* parent)
    : DataEntryWidget(Type::make_set(element_type), parent)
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
    connect(new_item, &QPushButton::clicked, this, &SetDataEntry::newItem);
    controls->addWidget(new_item);

    auto* delete_all = new QPushButton(loadIcon(Icon::DeleteAll), en::DeleteAll());
    delete_all->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    connect(delete_all, &QPushButton::clicked, this, &SetDataEntry::clearItems);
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
    std::unordered_set<Payload> set;
    for (auto* widget : element_widgets)
        set.insert(std::move(*widget->makePayload().as<Payload>()));
    return reflector::make_box<core::typing::SetPayload>(std::move(set));
}

reflector::box SetDataEntry::makePayload() const
{
#define MAKE_PAYLOAD(Payload) return makePayloadImpl<Payload>(element_widgets_);
    CRUCIBLE_CORE_TYPING_PAYLOAD_SWITCH(type().underlying(0).simplex().kind, MAKE_PAYLOAD);
#undef MAKE_PAYLOAD

    throw std::runtime_error("Unsupported type");
}

void SetDataEntry::setData(StorageState state, const reflector::box& payload)
{
    if (auto* pld = payload.as<core::typing::SetPayload>())
        setData(state, *pld);
    else
        LOG.error(kModules) << "Cannot pass non-set payload to set data entry";
}

bool SetDataEntry::isComplete() const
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
    const core::typing::SetPayload& payload,
    std::vector<DataEntryWidget*>& element_widgets,
    SetDataEntry& data_entry,
    void (SetDataEntry::* pop_item)(),
    void (SetDataEntry::* new_item)())
{
    auto* set = payload.value.as<std::unordered_set<Payload>>();
    if (!set)
    {
        LOG.error(kModules) << "Set data entry subtype does not match set payload subtype";
        return;
    }

    if (element_widgets.size() > set->size())
    {
        while (element_widgets.size() > set->size())
            (data_entry.*pop_item)();
    }
    else if (element_widgets.size() < set->size())
    {
        while (element_widgets.size() < set->size())
            (data_entry.*new_item)();
    }

    size_t i = 0;
    for (const auto& el : *set)
    {
        static_cast<DataEntryExtension<Payload>*>(element_widgets[i])->setData(
            core::typing::StorageState::Initialized, el);
        Q_EMIT element_widgets[i]->editingFinished();
        ++i;
    }
}

void SetDataEntry::setData(StorageState state, const core::typing::SetPayload& payload)
{
    QSignalBlocker blocker(this);

#define SET_DATA(Payload) setDataImpl<Payload>( \
        payload, \
        element_widgets_, \
        *this, \
        &SetDataEntry::popItem, \
        &SetDataEntry::newItem);

    CRUCIBLE_CORE_TYPING_PAYLOAD_SWITCH(type().underlying(0).simplex().kind, SET_DATA)
#undef SET_DATA
}

void SetDataEntry::newItem()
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
    widget->setContentsMargins(4, 4, 4, 4);
    element_widgets_.push_back(widget);

    connect(delete_item, &QToolButton::clicked, this, [this, category]() { removeItem(category); });

    connect(widget, &DataEntryWidget::editingFinished, this, &DataEntryWidget::editingFinished);
    connect(widget, &DataEntryWidget::editingFinished, this, [this, category, widget]() {
        syncDuplicates(duplicates_.check(category, widget->makePayload()));
    });

    syncDuplicates(duplicates_.check(category, widget->makePayload()));

    Q_EMIT editingFinished();
}

void SetDataEntry::clearItems()
{
    tree_->clear();
    element_widgets_.clear();
    duplicates_.clear();

    Q_EMIT editingFinished();
}

void SetDataEntry::removeItem(QTreeWidgetItem* item)
{
    const size_t row = tree_->indexFromItem(item).row();
    element_widgets_.erase(element_widgets_.begin() + row);
    syncDuplicates(duplicates_.remove(item));
    delete item;

    for (size_t i = row; i < tree_->topLevelItemCount(); ++i)
        tree_->topLevelItem(i)->setText(0, QString::number(i));

    Q_EMIT editingFinished();
}

void SetDataEntry::popItem()
{
    const int row = tree_->topLevelItemCount() - 1;
    if (row < 0)
        return;

    QTreeWidgetItem* item = tree_->takeTopLevelItem(row);
    element_widgets_.erase(element_widgets_.begin() + row);
    syncDuplicates(duplicates_.remove(item));
    delete item;

    Q_EMIT editingFinished();
}

void SetDataEntry::syncDuplicates(const decltype(duplicates_)::Change& duplicate_change)
{
    auto batcher = tree_->batchViewportUpdate();

    for (auto* item : duplicate_change.new_duplicates)
    {
        size_t idx = tree_->indexOfTopLevelItem(item);
        tree_->setOutline(idx, Color::Warning);
        tree_->topLevelItem(idx)->setToolTip(0, en::Warnings.SetDuplicateItemWillBePruned());
    }

    for (auto* item : duplicate_change.new_unique)
    {
        size_t idx = tree_->indexOfTopLevelItem(item);
        tree_->setOutline(idx, Color::None);
        tree_->topLevelItem(idx)->setToolTip(0, {});
    }
}

} // crucible::gui

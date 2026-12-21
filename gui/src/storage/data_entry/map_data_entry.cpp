#include <crucible/gui/storage/data_entry/map_data_entry.hpp>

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

MapDataEntry::MapDataEntry(const Type& key_type, const Type& value_type, QWidget* parent)
    : DataEntryWidget(Type::make_map(key_type, value_type), parent)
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
    connect(new_item, &QPushButton::clicked, this, &MapDataEntry::newItem);
    controls->addWidget(new_item);

    auto* delete_all = new QPushButton(loadIcon(Icon::DeleteAll), en::DeleteAll());
    delete_all->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    connect(delete_all, &QPushButton::clicked, this, &MapDataEntry::clearItems);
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

template<typename KeyPayload, typename ValuePayload>
static reflector::box makePayloadImpl(const auto& entry_widgets)
{
    std::unordered_map<KeyPayload, ValuePayload> map;

    for (const auto& [key_widget, value_widget] : entry_widgets)
    {
        map.emplace(
            std::move(*key_widget->makePayload().as<KeyPayload>()),
            std::move(*value_widget->makePayload().as<ValuePayload>()));
    }

    return reflector::make_box<core::typing::MapPayload>(
        std::move(map));
}

reflector::box MapDataEntry::makePayload() const
{
#define MAKE_PAYLOAD(KeyPayload, ValuePayload) \
        return makePayloadImpl<KeyPayload, ValuePayload>(entry_widgets_);

    CRUCIBLE_CORE_TYPING_PAYLOAD_SWITCH_2(
        type().underlying(0).simplex().kind,
        type().underlying(1).simplex().kind,
        MAKE_PAYLOAD);
    throw std::runtime_error("Unsupported type");

#undef MAKE_PAYLOAD
}

void MapDataEntry::setData(StorageState state, const reflector::box& payload)
{
    if (auto* pld = payload.as<core::typing::MapPayload>())
        setData(state, *pld);
    else
        LOG.error(kModules) << "Cannot pass non-map payload to map data entry";
}

bool MapDataEntry::isComplete() const
{
    auto typ = type();
    auto key_type = typ.underlying(0);
    auto value_type = typ.underlying(1);

    if (key_type.simplex().kind == Kind::Joker || key_type.has_type_descendant(Type::make_joker()))
    {
        for (auto [key, _] : entry_widgets_)
        {
            if (!key->isComplete())
                return false;
        }
    }

    if (value_type.simplex().kind == Kind::Joker || value_type.has_type_descendant(Type::make_joker()))
    {
        for (auto [_, value] : entry_widgets_)
        {
            if (!value->isComplete())
                return false;
        }
    }

    return true;
}

template<typename KeyPayload, typename ValuePayload>
static void setDataImpl(
    const core::typing::MapPayload& payload,
    std::vector<std::pair<DataEntryWidget*, DataEntryWidget*>>& entry_widgets,
    MapDataEntry& data_entry,
    void (MapDataEntry::* pop_item)(),
    void (MapDataEntry::* new_item)())
{
    auto* map = payload.value.as<std::unordered_map<KeyPayload, ValuePayload>>();
    if (!map)
    {
        LOG.error(kModules) << "Map data entry subtype does not match map payload subtype";
        return;
    }

    if (entry_widgets.size() > map->size())
    {
        while (entry_widgets.size() > map->size())
            (data_entry.*pop_item)();
    }
    else if (entry_widgets.size() < map->size())
    {
        while (entry_widgets.size() < map->size())
            (data_entry.*new_item)();
    }

    size_t i = 0;
    for (const auto& [key, value] : *map)
    {
        static_cast<DataEntryExtension<KeyPayload>*>(entry_widgets[i].first)->setData(
            core::typing::StorageState::Initialized, key);
        static_cast<DataEntryExtension<ValuePayload>*>(entry_widgets[i].second)->setData(
            core::typing::StorageState::Initialized, value);
        Q_EMIT entry_widgets[i].first->editingFinished();
        Q_EMIT entry_widgets[i].second->editingFinished();
        ++i;
    }
}

void MapDataEntry::setData(StorageState state, const core::typing::MapPayload& payload)
{
    QSignalBlocker blocker(this);

#define SET_DATA(KeyPayload, ValuePayload) setDataImpl<KeyPayload, ValuePayload>( \
            payload, \
            entry_widgets_, \
            *this, \
            &MapDataEntry::popItem, \
            &MapDataEntry::newItem);

    CRUCIBLE_CORE_TYPING_PAYLOAD_SWITCH_2(
        type().underlying(0).simplex().kind,
        type().underlying(1).simplex().kind,
        SET_DATA)
#undef SET_DATA
}

void MapDataEntry::newItem()
{
    QToolButton* delete_item = nullptr;
    auto* category = tree_->newCategory(
        QString::number(entry_widgets_.size()),
        {
            .inline_buttons = {
                {
                    .icon = Icon::Delete,
                    .button = &delete_item,
                    .tooltip = en::DeleteItem()
                }
            }
        });

    auto* entry_widget = new QWidget();
    
    auto* entry_layout = new QVBoxLayout(entry_widget);
    entry_layout->setContentsMargins(0, 0, 0, 0);

    auto* key_widget = DataEntryWidget::makeNew(type().underlying(0));
    entry_layout->addWidget(key_widget);

    addSeparator(*entry_layout, 2u);

    auto* value_widget = DataEntryWidget::makeNew(type().underlying(1));
    entry_layout->addWidget(value_widget);

    tree_->setItemWidget(new QTreeWidgetItem(category), 0, entry_widget);
    entry_widget->setContentsMargins(4, 4, 4, 4);
    entry_widgets_.push_back(std::make_pair(key_widget, value_widget));

    connect(delete_item, &QToolButton::clicked, this, [this, category]() { removeItem(category); });
    
    connect(key_widget, &DataEntryWidget::editingFinished, this, &DataEntryWidget::editingFinished);
    connect(key_widget, &DataEntryWidget::editingFinished, this, [this, category, key_widget]() {
        syncDuplicates(duplicates_.check(category, key_widget->makePayload()));
    });

    connect(value_widget, &DataEntryWidget::editingFinished, this, &DataEntryWidget::editingFinished);

    syncDuplicates(duplicates_.check(category, key_widget->makePayload()));

    Q_EMIT editingFinished();
}

void MapDataEntry::clearItems()
{
    tree_->clear();
    entry_widgets_.clear();
    duplicates_.clear();

    Q_EMIT editingFinished();
}

void MapDataEntry::removeItem(QTreeWidgetItem* item)
{
    const size_t row = tree_->indexFromItem(item).row();
    entry_widgets_.erase(entry_widgets_.begin() + row);
    syncDuplicates(duplicates_.remove(item));
    delete item;

    for (size_t i = row; i < tree_->topLevelItemCount(); ++i)
        tree_->topLevelItem(i)->setText(0, QString::number(i));

    Q_EMIT editingFinished();
}

void MapDataEntry::popItem()
{
    const int row = tree_->topLevelItemCount() - 1;
    if (row < 0)
        return;

    QTreeWidgetItem* item = tree_->takeTopLevelItem(row);
    entry_widgets_.erase(entry_widgets_.begin() + row);
    syncDuplicates(duplicates_.remove(item));
    delete item;

    Q_EMIT editingFinished();
}

void MapDataEntry::syncDuplicates(const decltype(duplicates_)::Change& duplicate_change)
{
    auto batcher = tree_->batchViewportUpdate();

    for (auto* item : duplicate_change.new_duplicates)
    {
        size_t idx = tree_->indexOfTopLevelItem(item);
        tree_->setOutline(idx, Color::Warning);
        tree_->topLevelItem(idx)->setToolTip(0, en::Warnings.MapDuplicateKeyWillBePruned());
    }

    for (auto* item : duplicate_change.new_unique)
    {
        size_t idx = tree_->indexOfTopLevelItem(item);
        tree_->setOutline(idx, Color::None);
        tree_->topLevelItem(idx)->setToolTip(0, {});
    }
}

} // crucible::gui

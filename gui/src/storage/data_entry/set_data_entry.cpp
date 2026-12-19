#include <crucible/gui/storage/data_entry/set_data_entry.hpp>

#include <crucible/gui/util/colors.hpp>
#include <crucible/gui/util/layout_helpers.hpp>
#include <crucible/gui/util/standard_tree.hpp>

#include <crucible/core/typing/storage.hpp>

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

    controls->addStretch();

    layout->addLayout(controls);
}

reflector::box SetDataEntry::makePayload() const
{
#define MAKE_PAYLOAD(Payload) \
        std::unordered_set<Payload> set; \
        for (auto* widget : element_widgets_) \
            set.insert(std::move(*widget->makePayload().as<Payload>())); \
        return reflector::make_box<core::typing::SetPayload>(std::move(set)); \

    CRUCIBLE_CORE_TYPING_PAYLOAD_SWITCH(type().underlying(0).simplex().kind, MAKE_PAYLOAD);
    throw std::runtime_error("Unsupported type");

#undef MAKE_PAYLOAD
}

DataEntryWidget::StorageState SetDataEntry::storageState() const
{
    return StorageState::Initialized;
}

bool SetDataEntry::isComplete() const
{
    // TODO optimize: early return true if no joker anywhere in template types

    for (auto* element : element_widgets_)
    {
        if (!element->isComplete())
            return false;
    }

    return true;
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

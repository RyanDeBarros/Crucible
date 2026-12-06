#include <crucible/gui/storage/data_entry/set_data_entry.hpp>

#include <crucible/gui/util/layout_helpers.hpp>
#include <crucible/gui/util/logger_include.hpp>
#include <crucible/gui/util/standard_tree.hpp>
#include <crucible/gui/util/stylesheet.hpp>

#include <QHBoxLayout>
#include <QPushButton>
#include <QToolButton>
#include <QTreeWidgetItem>
#include <QVBoxLayout>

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

    addSeparator(*this, *layout);

    auto* controls = new QVBoxLayout();

    auto* new_item = new QPushButton(loadIcon(Icon::Plus), tr("New item"));
    new_item->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    connect(new_item, &QPushButton::clicked, this, &SetDataEntry::newItem);
    controls->addWidget(new_item);

    auto* delete_all = new QPushButton(loadIcon(Icon::DeleteAll), tr("Delete all"));
    delete_all->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    connect(delete_all, &QPushButton::clicked, this, &SetDataEntry::clearItems);
    controls->addWidget(delete_all);

    controls->addStretch();

    layout->addLayout(controls);
}

reflector::box SetDataEntry::makePayload() const
{
#define MAKE_PAYLOAD_DELIM
#define MAKE_PAYLOAD(Kind, Payload) \
    case Kind: \
    { \
        std::unordered_set<Payload> set; \
        for (auto* widget : element_widgets_) \
            set.insert(std::move(*widget->makePayload().as<Payload>())); \
        return reflector::make_box<core::typing::SetPayload>(std::move(set)); \
    }

    switch (type().underlying(0).simplex().kind)
    {
        CRUCIBLE_CORE_TYPING_PAYLOAD_GENERATOR(MAKE_PAYLOAD, MAKE_PAYLOAD_DELIM);
    }

    throw std::runtime_error("Unsupported type");

#undef MAKE_PAYLOAD
#undef MAKE_PAYLOAD_DELIM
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
                    .tooltip = tr("Delete item")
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
    // TODO addWarningOutline()/removeOutline() calls viewport().update() - that can be batched until the end of for-loop. Add a batch mechanism that keeps track of whether an outline was set -> in dtor call update.

    for (auto* item : duplicate_change.new_duplicates)
    {
        size_t idx = tree_->indexOfTopLevelItem(item);
        tree_->setOutline(idx, Color::Warning);
        tree_->topLevelItem(idx)->setToolTip(0, tr("Set already contains element. Duplicate items will be pruned."));
    }

    for (auto* item : duplicate_change.new_unique)
    {
        size_t idx = tree_->indexOfTopLevelItem(item);
        tree_->setOutline(idx, Color::None);
        tree_->topLevelItem(idx)->setToolTip(0, {});
    }
}

} // crucible::gui

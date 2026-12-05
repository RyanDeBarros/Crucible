#include <crucible/gui/storage/data_entry/set_data_entry.hpp>

#include <crucible/gui/util/standard_tree.hpp>
#include <crucible/gui/util/layout_helpers.hpp>
#include <crucible/gui/util/logger_include.hpp>
#include <crucible/gui/util/outlines.hpp>

#include <QHBoxLayout>
#include <QPushButton>
#include <QToolButton>
#include <QTreeWidgetItem>
#include <QVBoxLayout>

// TODO warning outlines around equal elements - tooltip should just say duplicates will be removed - it shouldn't block the user from creating the set, except perhaps with a warning alert.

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
    connect(widget, &DataEntryWidget::editingFinished, this, &SetDataEntry::checkDuplicates);

    // TODO check duplicate new item

    Q_EMIT editingFinished();
}

void SetDataEntry::clearItems()
{
    tree_->clear();
    element_widgets_.clear();

    Q_EMIT editingFinished();
}

void SetDataEntry::removeItem(QTreeWidgetItem* item)
{
    const size_t row = tree_->indexFromItem(item).row();
    element_widgets_.erase(element_widgets_.begin() + row);
    delete item;

    for (size_t i = row; i < tree_->topLevelItemCount(); ++i)
        tree_->topLevelItem(i)->setText(0, QString::number(i));

    // TODO check if can remove warning from old duplicate

    Q_EMIT editingFinished();
}

void SetDataEntry::checkDuplicates()
{
    std::unordered_set<size_t> duplicate_indexes;

#define CHECK_DUPLICATES_DELIM
#define CHECK_DUPLICATES(Kind, Payload) \
    case Kind: \
    { \
        std::unordered_map<Payload, size_t> map; \
        for (size_t i = 0; i < element_widgets_.size(); ++i) \
        { \
            if (auto [it, unique] = map.insert( \
                { std::move(*element_widgets_[i]->makePayload().as<Payload>()), i }); !unique) \
            { \
                duplicate_indexes.insert(i); \
                duplicate_indexes.insert(it->second); \
            } \
        } \
        break; \
    }

    switch (type().underlying(0).simplex().kind)
    {
        CRUCIBLE_CORE_TYPING_PAYLOAD_GENERATOR(CHECK_DUPLICATES, CHECK_DUPLICATES_DELIM);
    }

#undef CHECK_DUPLICATES
#undef CHECK_DUPLICATES_DELIM

    for (size_t i = 0; i < element_widgets_.size(); ++i)
    {
        if (duplicate_indexes.contains(i))
        {
            tree_->addWarningOutline(i); // TODO this calls viewport().update() - that can be batched until the end of for-loop. Add a blocker mechanism for that
            tree_->topLevelItem(i)->setToolTip(
                0,
                tr("Set already contains element. Duplicate items will be pruned."));
        }
        else
        {
            tree_->removeOutline(i);
            tree_->topLevelItem(i)->setToolTip(0, {});
        }
        //syncWarningOutline(
        //    //*tree_->topLevelItem(i)->treeWidget(),
        //    *tree_->itemWidget(tree_->topLevelItem(i), 0),
        //    //*tree_->widget(i),
        //    //*element_widgets_[i],
        //    duplicate_indexes.contains(i),
        //    tr("Set already contains element. Duplicate items will be pruned."));
    }
}

} // crucible::gui

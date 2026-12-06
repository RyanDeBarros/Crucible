#include <crucible/gui/util/standard_tree.hpp>

#include <crucible/gui/util/logger_include.hpp>

#include <QApplication>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QPainter>
#include <QToolButton>

namespace crucible::gui
{

StandardTree::ViewportUpdateBatcher::ViewportUpdateBatcher(StandardTree& tree)
    : tree_(tree)
{
    if (tree_.viewport_update_batcher_)
        LOG.warning(kApp) << "Cannot init viewport update batcher. Standard tree already has one active.";
    else
        tree_.viewport_update_batcher_ = this;
}

StandardTree::ViewportUpdateBatcher::ViewportUpdateBatcher(ViewportUpdateBatcher&& o) noexcept
    : tree_(o.tree_)
    , flush_(o.flush_)
{
    o.flush_ = false;
    if (tree_.viewport_update_batcher_ == &o)
        tree_.viewport_update_batcher_ = this;
}

StandardTree::ViewportUpdateBatcher::~ViewportUpdateBatcher()
{
    if (tree_.viewport_update_batcher_ == this)
    {
        if (flush_)
            tree_.viewport()->update();

        tree_.viewport_update_batcher_ = nullptr;
    }
}

void StandardTree::ViewportUpdateBatcher::batch()
{
    flush_ = true;
}

StandardTree::TreeStyle::TreeStyle(Config& config, QStyle* style)
    : QProxyStyle(style)
    , config(config)
{
}

void StandardTree::TreeStyle::drawPrimitive(
    PrimitiveElement element,
    const QStyleOption* option,
    QPainter* painter,
    const QWidget* widget) const
{
    if (!config.show_hover)
    {
        if ((option->state & (State_MouseOver | State_Selected))
            && (element == PE_PanelItemViewItem || element == PE_PanelItemViewRow))
        {
            return;
        }

        // TODO else -> change colors - alternating colors + hover color overlap
    }

    if (element != PE_IndicatorBranch)
    {
        QProxyStyle::drawPrimitive(element, option, painter, widget);
        return;
    }

    if (!(option->state & State_Children))
        return;

    const QRect target(
        option->rect.center().x(),
        option->rect.top() + (option->rect.height() - config.icon_width) / 2,
        config.icon_width,
        config.icon_width);

    loadIcon((option->state & State_Open) ? Icon::ExpandDown : Icon::ExpandRight).paint(painter, target);
}

QRect StandardTree::TreeStyle::subElementRect(
    SubElement element,
    const QStyleOption* option,
    const QWidget* widget) const
{
    QRect rect = QProxyStyle::subElementRect(element, option, widget);

    if (element == SE_TreeViewDisclosureItem)
        rect.adjust(config.icon_width / 2, 0, config.icon_width / 2, 0);

    return rect;
}

StandardTree::TreeItemDelegate::TreeItemDelegate(Config& config, QWidget* parent)
    : QStyledItemDelegate(parent)
    , config(config)
{
}

void StandardTree::TreeItemDelegate::paint(
    QPainter* painter,
    const QStyleOptionViewItem& option,
    const QModelIndex& index) const
{
    QStyleOptionViewItem opt(option);
    initStyleOption(&opt, index);

    if (!config.show_hover)
        opt.state &= ~(QStyle::State_MouseOver | QStyle::State_Selected);

    QStyle* style = opt.widget ? opt.widget->style() : QApplication::style();

    QRect text_rect = style->subElementRect(QStyle::SE_ItemViewItemText, &opt, opt.widget);

    const QString text = opt.text;

    opt.text.clear();
    opt.icon = QIcon();

    style->drawControl(QStyle::CE_ItemViewItem, &opt, painter, opt.widget);

    if (text.isEmpty())
        return;

    text_rect.translate(config.indentation, 0);

    const QString elided = option.fontMetrics.elidedText(text, option.textElideMode, text_rect.width());

    const auto role = (option.state & QStyle::State_Selected)
        ? QPalette::HighlightedText
        : QPalette::Text;

    painter->save();
    painter->setFont(option.font);

    style->drawItemText(
        painter,
        text_rect,
        option.displayAlignment,
        option.palette,
        option.state & QStyle::State_Enabled,
        elided,
        role);

    painter->restore();
}

StandardTree::StandardTree(Config config, QWidget* parent)
    : QTreeWidget(parent)
    , config_(config)
{
    setHeaderHidden(true);
    setRootIsDecorated(true);
    setIndentation(config_.indentation);

    setStyle(new TreeStyle(config_, style()));
    setItemDelegate(new TreeItemDelegate(config_, this));
}

QTreeWidgetItem* StandardTree::newCategory(const QString& title, const CategoryConfig& config)
{
    auto* category = new QTreeWidgetItem(this, { title });

    QFont category_font = font();
    category_font.setBold(config.bold);
    category_font.setItalic(config.italic);
    category->setFont(0, category_font);

    category->setForeground(0, palette().color(QPalette::Text));
    category->setFlags(category->flags() & ~Qt::ItemIsSelectable);
    category->setSizeHint(0, QSize(0, config_.category_height));

    if (!config.inline_buttons.empty())
    {
        auto* widget = new QWidget(this);
        auto* layout = new QHBoxLayout(widget);
        layout->setContentsMargins(2, 0, 4, 0);
        layout->addStretch();

        for (const auto& inline_button : config.inline_buttons)
        {
            if (!inline_button.button)
            {
                LOG.warning(kApp)
                    << "Attempted to pass inline button with no out pointer to standard tree category";
                continue;
            }

            auto* button = new QToolButton(widget);
            *inline_button.button = button;
            button->setIcon(loadIcon(inline_button.icon));
            button->setAutoRaise(true);
            button->setToolTip(inline_button.tooltip);

            layout->addWidget(button);
        }
        
        setItemWidget(category, 0, widget);
    }

    return category;
}

QTreeWidgetItem* StandardTree::newSpacer(QTreeWidgetItem* parent) const
{
    if (!config_.spacer_role)
        throw std::runtime_error("Spacer role is not configured");

    auto* spacer = new QTreeWidgetItem(parent);
    spacer->setData(0, *config_.spacer_role, true);
    spacer->setSizeHint(0, QSize(0, config_.spacer_height));
    spacer->setFlags(Qt::NoItemFlags);
    spacer->setForeground(0, Qt::transparent);
    spacer->setBackground(0, Qt::transparent);
    return spacer;
}

StandardTree::ViewportUpdateBatcher StandardTree::batchViewportUpdate()
{
    return ViewportUpdateBatcher(*this);
}

void StandardTree::setOutline(QTreeWidgetItem& category, Color color)
{
    category.setData(0, OutlineRole, static_cast<int>(color));

    if (viewport_update_batcher_)
        viewport_update_batcher_->batch();
    else
        viewport()->update();
}

void StandardTree::setOutline(size_t row, Color color)
{
    setOutline(*topLevelItem(row), color);
}

void StandardTree::drawRow(
    QPainter* painter,
    const QStyleOptionViewItem& option,
    const QModelIndex& index) const
{
    if (config_.spacer_role && index.data(*config_.spacer_role).toBool())
        return;

    QTreeWidget::drawRow(painter, option, index);
}

void StandardTree::paintEvent(QPaintEvent* event)
{
    QTreeWidget::paintEvent(event);

    QPainter painter(viewport());
    painter.setRenderHint(QPainter::Antialiasing);

    const auto is_spacer = [this](const QTreeWidgetItem* item) {
        return config_.spacer_role && item->data(0, *config_.spacer_role).toBool();
    };

    const auto last_visible_descendant = [&is_spacer](const auto& self, QTreeWidgetItem* item) -> QTreeWidgetItem* {
        if (!item->isExpanded())
            return item;

        for (int i = item->childCount() - 1; i >= 0; --i)
        {
            auto* child = item->child(i);

            if (child->isHidden() || is_spacer(child))
                continue;

            return self(self, child);
        }

        return item;
    };

    for (int i = 0; i < topLevelItemCount(); ++i)
    {
        auto* category = topLevelItem(i);

        const auto color = static_cast<Color>(category->data(0, OutlineRole).toInt());
        if (color == Color::None)
            continue;

        if (category->isHidden())
            continue;

        auto* last = last_visible_descendant(
            last_visible_descendant,
            category);

        const QRect first_rect = visualItemRect(category);
        const QRect last_rect = visualItemRect(last);

        if (!first_rect.isValid() || !last_rect.isValid())
            continue;

        const QRect bounds = first_rect.united(last_rect);

        painter.setPen(QPen(loadColor(color), 1));
        painter.setBrush(Qt::NoBrush);

        painter.drawRect(bounds.adjusted(-config_.icon_width / 2, 0, -2, -2));
    }
}

} // crucible::gui

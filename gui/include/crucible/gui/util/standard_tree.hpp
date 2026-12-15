#pragma once

#include <crucible/gui/util/colors.hpp>
#include <crucible/gui/util/icons.hpp>

#include <QProxyStyle>
#include <QStyledItemDelegate>
#include <QTreeWidget>

class QToolButton;

namespace crucible::gui
{

class StandardTree
    : public QTreeWidget
{
public:
    struct Config
    {
        int icon_width = 16;
        int indentation = 12;
        int category_height = 24;
        std::optional<int> spacer_role;
        int spacer_height = 8;
        bool show_hover = true;
    };

    struct CategoryConfig
    {
        struct InlineButton
        {
            Icon icon;
            mutable QToolButton** button = nullptr;
            QString tooltip;
        };

        bool bold = true;
        bool italic = true;
        std::vector<InlineButton> inline_buttons;
    };
    
    enum Role
    {
        OutlineRole = Qt::UserRole + 100
    };

    class ViewportUpdateBatcher
    {
        friend class StandardTree;

        StandardTree& tree_;
        bool flush_ = false;

        ViewportUpdateBatcher(StandardTree& tree);

    public:
        ViewportUpdateBatcher(const ViewportUpdateBatcher&) = delete;
        ViewportUpdateBatcher(ViewportUpdateBatcher&&) noexcept;
        ~ViewportUpdateBatcher();

        ViewportUpdateBatcher& operator=(ViewportUpdateBatcher&&) = delete;

    private:
        void batch();
    };

private:
    class TreeStyle
        : public QProxyStyle
    {
    public:
        Config& config;

        explicit TreeStyle(Config& config, QStyle* style = nullptr);

        void drawPrimitive(
            PrimitiveElement element,
            const QStyleOption* option,
            QPainter* painter,
            const QWidget* widget = nullptr) const override;
        
        QRect subElementRect(
            SubElement element,
            const QStyleOption* option,
            const QWidget* widget = nullptr) const override;
    };

    class TreeItemDelegate
        : public QStyledItemDelegate
    {
    public:
        Config& config;

        explicit TreeItemDelegate(Config& config, QWidget* parent = nullptr);

        void paint(
            QPainter* painter,
            const QStyleOptionViewItem& option,
            const QModelIndex& index) const override;
    };

private:
    Config config_;
    ViewportUpdateBatcher* viewport_update_batcher_ = nullptr;

public:
    explicit StandardTree(Config config = {}, QWidget* parent = nullptr);

    QTreeWidgetItem* newCategory(const QString& title, const CategoryConfig& config = {});
    QTreeWidgetItem* newSpacer(QTreeWidgetItem* parent = nullptr) const;

    ViewportUpdateBatcher batchViewportUpdate();
    void setOutline(QTreeWidgetItem& category, Color color);
    void setOutline(size_t row, Color color);

protected:
    void drawRow(
        QPainter* painter,
        const QStyleOptionViewItem& option,
        const QModelIndex& index) const override;

    void paintEvent(QPaintEvent* event) override;
};

} // crucible::gui

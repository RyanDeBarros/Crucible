#pragma once

#include <crucible/gui/storage/type_selector/opt_type.hpp>

#include <crucible/gui/util/colors.hpp>
#include <crucible/gui/util/reg_views.hpp>

#include <QWidget>

namespace crucible::gui
{

class TypeSelector
    : public QWidget
{
    Q_OBJECT;

private:
    struct NodeLayout;

public:
    using Type = core::typing::Type;
    using Simplex = core::typing::Simplex;
    using Kind = core::typing::Kind;
    using UserInstance = core::typing::UserInstance;
    using Path = std::vector<size_t>;
    using FilterFn = std::function<bool(const Simplex&)>;

    struct Entry
    {
        QString name;
        Simplex simplex;
        QColor color;

        Entry(EnumsReadView enum_view, StructsReadView struct_view, Simplex simplex);
    };

    struct Config
    {
        FilterFn filter = [](const Simplex&) { return true; };
        Color outline = Color::None;
        bool readonly;

        QFont transformFont(QFont font) const;
        QSize calculateSize(const OptType& node, const QFont& font) const;
        NodeLayout calculateLayout(const OptType& node, const QRect& rect, const QFont& font) const;
    };

private:
    struct NodeLayout
    {
        QRect rect;
        std::vector<NodeLayout> children;
    };

    class TypePopup;

private:
    OptType root_;
    TypePopup* popup_ = nullptr;
    NodeLayout layout_;
    std::optional<Path> hovered_path_;

    Config config_;

public:
    explicit TypeSelector(Config config = {}, QWidget* parent = nullptr);

signals:
    void editingFinished();
    void layoutSizeChanged();

public:
    QSize minimumSizeHint() const override;
    QSize sizeHint() const override;

    OptType type() const;
    void setType(OptType type);
    Color outline() const;
    void setOutline(Color color);
    bool isReadOnly() const;
    void setReadOnly(bool readonly);

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void leaveEvent(QEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;

private:
    void init();

    void rebuildLayout();
    void openPopup(Path path, const QRect& rect);
    void selectSimplex(const Path& path, Simplex simplex);
    OptType* findNode(std::span<const size_t> path);

    std::optional<Path> hitTest(const NodeLayout& layout, const QPoint& pos) const;
    const NodeLayout& layoutAtPath(const NodeLayout& root, const Path& path) const;
    void paintNode(
        QPainter* painter,
        const OptType& node,
        const Path& path,
        const NodeLayout& layout,
        const QFont& font,
        const QPalette& palette) const;
};

} // crucible::gui

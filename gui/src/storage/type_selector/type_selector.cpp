#include <crucible/gui/storage/type_selector/type_selector.hpp>

#include <crucible/gui/util/colors.hpp>
#include <crucible/gui/util/fuzzy.hpp>
#include <crucible/gui/util/repr.hpp>
#include <crucible/gui/util/standard_tree.hpp>

#include <crucible/core/typing/enum_registry.hpp>
#include <crucible/core/typing/struct_registry.hpp>

#include <QLineEdit>
#include <QMouseEvent>
#include <QPainter>
#include <QVBoxLayout>

#include <generated/strings.h>

namespace crucible::gui
{

constexpr int kHalfMargin = 3;
constexpr int kPadding = 6;
constexpr int kSpacing = 3;

static QColor colorForKind(TypeSelector::Kind kind)
{
    switch (kind)
    {
    case TypeSelector::Kind::Bool:
        return loadColor(Color::Type_Bool);

    case TypeSelector::Kind::Int:
        return loadColor(Color::Type_Int);

    case TypeSelector::Kind::Float:
        return loadColor(Color::Type_Float);

    case TypeSelector::Kind::String:
        return loadColor(Color::Type_String);

    case TypeSelector::Kind::Pointer:
        return loadColor(Color::Type_Pointer);

    case TypeSelector::Kind::Enum:
        return loadColor(Color::Type_Enum);

    case TypeSelector::Kind::List:
        return loadColor(Color::Type_List);

    case TypeSelector::Kind::Set:
        return loadColor(Color::Type_Set);

    case TypeSelector::Kind::Map:
        return loadColor(Color::Type_Map);

    case TypeSelector::Kind::Struct:
        return loadColor(Color::Type_Struct);

    case TypeSelector::Kind::Joker:
        return loadColor(Color::Type_Joker);

    default:
        return loadColor(Color::Type_Unselected);
    }
}

TypeSelector::Entry::Entry(EnumsReadView enum_view, StructsReadView struct_view, Simplex simplex)
    : name(simplexToString(enum_view, struct_view, simplex))
    , simplex(simplex)
    , color(colorForKind(simplex.kind))
{
}

QFont TypeSelector::Config::transformFont(QFont font) const
{
    if (!readonly)
        font.setWeight(QFont::Bold);
    font.setItalic(readonly);
    return font;
}

QSize TypeSelector::Config::calculateSize(const OptType& type, const QFont& font) const
{
    static const QSize kExtraSize((kPadding + 2 * kHalfMargin) * 2, (kPadding + 2 * kHalfMargin) * 2);

    QFontMetrics metrics(transformFont(font));

    const QString name = type.simplex
        ? simplexToString(*type.simplex)
        : QStringLiteral("--%1--").arg(en::Select_lowercase());

    const QSize label(metrics.horizontalAdvance(name), metrics.height());

    if (type.arguments.empty())
        return label + kExtraSize;

    int width = label.width() + kSpacing;
    int height = label.height();

    for (const auto& argument : type.arguments)
    {
        const QSize child = calculateSize(argument, font);
        width += child.width() + kSpacing;
        height = std::max(height, child.height());
    }

    return QSize(width, height) + kExtraSize;
}

TypeSelector::NodeLayout TypeSelector::Config::calculateLayout(
    const OptType& type,
    const QRect& rect,
    const QFont& font) const
{
    NodeLayout result;
    result.rect = rect;

    if (!type.simplex || type.arguments.empty())
        return result;

    const QFontMetrics metrics(transformFont(font));
    const QString name = simplexToString(*type.simplex);

    int x = rect.left() + kPadding + kHalfMargin * 2 + metrics.horizontalAdvance(name) + kSpacing;

    for (const auto& argument : type.arguments)
    {
        QSize size = calculateSize(argument, font);
        QRect child_rect(x, rect.y() + (rect.size().height() - size.height()) / 2, size.width(), size.height());
        result.children.push_back(calculateLayout(argument, child_rect, font));
        x += size.width() + kSpacing;
    }

    return result;
}

class TypeSelector::TypePopup
    : public QFrame
{
public:
    enum Role
    {
        KindRole = Qt::UserRole,
        UserInstanceRole,
        SpacerRole,
    };

    TypeSelector& selector;
    Path path;
    QLineEdit* search = nullptr;
    StandardTree* tree = nullptr;

    explicit TypePopup(TypeSelector& selector)
        : QFrame(&selector, Qt::Popup)
        , selector(selector)
    {
        setFrameShape(QFrame::StyledPanel);
        setMinimumWidth(240);

        auto* layout = new QVBoxLayout(this);
        layout->setContentsMargins(5, 5, 5, 5);

        search = new QLineEdit(this);
        search->setPlaceholderText(en::SearchTypes());

        tree = new StandardTree({ .spacer_role = SpacerRole }, this);

        layout->addWidget(search);
        layout->addWidget(tree);

        connect(search, &QLineEdit::textChanged, this, &TypePopup::setFilter);

        connect(tree, &QTreeWidget::itemDoubleClicked, this, [this](QTreeWidgetItem* item, int) {
            if (!item || item->childCount() > 0)
                return;

            const Kind kind = static_cast<Kind>(item->data(0, TypePopup::KindRole).toInt());

            if (kind != Kind::None)
            {
                const UserInstance user = static_cast<UserInstance>(
                    item->data(0, TypePopup::UserInstanceRole).toInt());
                this->selector.selectSimplex(this->path, { .kind = kind, .user = user });
                hide();
            }
        });
    }

    void addCategory(const QString& title, std::vector<Entry> entries)
    {
        auto* category = tree->newCategory(title);
        category->setExpanded(true);
        category->setHidden(entries.empty());

        for (const Entry& entry : entries)
        {
            auto* item = new QTreeWidgetItem(category, { entry.name });

            item->setData(0, KindRole, static_cast<int>(entry.simplex.kind));
            item->setData(0, UserInstanceRole, static_cast<int>(entry.simplex.user));
        }

        tree->newSpacer(category);
    };

    void setFilter(const QString& text) const
    {
        for (int i = 0; i < tree->topLevelItemCount(); ++i)
        {
            auto* category = tree->topLevelItem(i);
            bool any_visible = false;

            for (int j = 0; j < category->childCount(); ++j)
            {
                auto* item = category->child(j);

                if (item->data(0, SpacerRole).toBool())
                {
                    item->setHidden(false);
                    continue;
                }

                bool visible = fuzzyContains(item->text(0), text);
                if (visible)
                {
                    visible &= selector.config_.filter({
                        .kind = static_cast<Kind>(item->data(0, KindRole).toInt()),
                        .user = static_cast<UserInstance>(item->data(0, UserInstanceRole).toInt())
                    });
                }

                item->setHidden(!visible);
                any_visible |= visible;
            }

            category->setHidden(!any_visible);
        }
    }
};

TypeSelector::TypeSelector(Config config, QWidget* parent)
    : QWidget(parent)
    , config_(std::move(config))
    , popup_(new TypePopup(*this))
{
    init();
}

QSize TypeSelector::minimumSizeHint() const
{
    return config_.calculateSize(root_, font());
}

QSize TypeSelector::sizeHint() const
{
    return config_.calculateSize(root_, font());
}

OptType TypeSelector::type() const
{
    return root_;
}

void TypeSelector::setType(OptType type)
{
    root_ = std::move(type);
    rebuildLayout();
    updateGeometry();
    update();
    Q_EMIT layoutSizeChanged();
}

Color TypeSelector::outline() const
{
    return config_.outline;
}

void TypeSelector::setOutline(Color color)
{
    config_.outline = color;
    update();
}

bool TypeSelector::isReadOnly() const
{
    return config_.readonly;
}

void TypeSelector::setReadOnly(bool readonly)
{
    config_.readonly = readonly;
    update();
}

void TypeSelector::paintEvent(QPaintEvent*)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    rebuildLayout();
    paintNode(&painter, root_, {}, layout_, font(), palette());
}

void TypeSelector::mousePressEvent(QMouseEvent* event)
{
    if (!config_.readonly)
    {
        if (const auto path = hitTest(layout_, event->pos()))
            openPopup(*path, layoutAtPath(layout_, *path).rect);
    }

    QWidget::mousePressEvent(event);
}

void TypeSelector::mouseMoveEvent(QMouseEvent* event)
{
    if (!config_.readonly)
    {
        auto path = hitTest(layout_, event->pos());

        if (path != hovered_path_)
        {
            hovered_path_ = path;
            update();
        }
    }

    QWidget::mouseMoveEvent(event);
}

void TypeSelector::leaveEvent(QEvent* event)
{
    if (!config_.readonly)
    {
        if (hovered_path_)
        {
            hovered_path_.reset();
            update();
        }
    }

    QWidget::leaveEvent(event);
}

void TypeSelector::resizeEvent(QResizeEvent* event)
{
    rebuildLayout();

    QWidget::resizeEvent(event);
}

void TypeSelector::init()
{
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
    setFocusPolicy(Qt::StrongFocus);
    setMouseTracking(true);
}

void TypeSelector::rebuildLayout()
{
    const QSize size = config_.calculateSize(root_, font());
    const QRect expression_rect(0, (height() - size.height()) / 2, size.width(), size.height());
    layout_ = config_.calculateLayout(root_, expression_rect, font());
}

void TypeSelector::openPopup(Path path, const QRect& rect)
{
    popup_->path = std::move(path);
    popup_->tree->clear();

    auto enum_lock = core::typing::gEnumRegistry.read();
    auto struct_lock = core::typing::gStructRegistry.read();

    popup_->addCategory("Primitive", {
        Entry(enum_lock(), struct_lock(), { .kind = Kind::Bool }),
        Entry(enum_lock(), struct_lock(), { .kind = Kind::Int }),
        Entry(enum_lock(), struct_lock(), { .kind = Kind::Float }),
        Entry(enum_lock(), struct_lock(), { .kind = Kind::String }),
        Entry(enum_lock(), struct_lock(), { .kind = Kind::Joker })
    });

    popup_->addCategory("Template", {
        Entry(enum_lock(), struct_lock(), { .kind = Kind::Pointer }),
        Entry(enum_lock(), struct_lock(), { .kind = Kind::List }),
        Entry(enum_lock(), struct_lock(), { .kind = Kind::Set }),
        Entry(enum_lock(), struct_lock(), { .kind = Kind::Map })
    });

    std::vector<Entry> user_enums;
    user_enums.reserve(enum_lock().size());
    for (auto it : enum_lock().range())
        user_enums.push_back(Entry(enum_lock(), struct_lock(), {.kind = Kind::Enum, .user = it.handle}));
    popup_->addCategory("Enum", user_enums);

    std::vector<Entry> user_structs;
    user_structs.reserve(struct_lock().size());
    for (auto it : struct_lock().range())
        user_structs.push_back(Entry(enum_lock(), struct_lock(), {.kind = Kind::Struct, .user = it.handle}));
    popup_->addCategory("Struct", user_structs);

    popup_->resize(280, 380);

    popup_->move(mapToGlobal(rect.bottomLeft()));
    popup_->setFilter({});
    popup_->show();

    popup_->search->setFocus();
}

void TypeSelector::selectSimplex(const Path& path, Simplex simplex)
{
    OptType replacement(simplex);
    replacement.arguments.resize(simplex.argcount());

    if (path.empty())
        root_ = std::move(replacement);
    else
    {
        if (OptType* parent = findNode(std::span<const size_t>(path.begin(), path.end() - 1)))
            parent->arguments[path.back()] = std::move(replacement);
        else
            return;
    }

    rebuildLayout();
    updateGeometry();
    update();

    Q_EMIT editingFinished();
    Q_EMIT layoutSizeChanged();
}

OptType* TypeSelector::findNode(std::span<const size_t> path)
{
    OptType* node = &root_;

    for (size_t index : path)
    {
        if (index >= node->arguments.size())
            return nullptr;

        node = &node->arguments[index];
    }

    return node;
}

std::optional<TypeSelector::Path> TypeSelector::hitTest(const NodeLayout& layout, const QPoint& pos) const
{
    if (!layout.rect.contains(pos))
        return std::nullopt;

    for (size_t i = 0; i < layout.children.size(); ++i)
    {
        if (auto path = hitTest(layout.children[i], pos))
        {
            path->insert(path->begin(), i);
            return path;
        }
    }

    return Path{};
}

const TypeSelector::NodeLayout& TypeSelector::layoutAtPath(
    const NodeLayout& root,
    const Path& path) const
{
    const NodeLayout* current = &root;

    for (size_t index : path)
        current = &current->children[index];

    return *current;
}

void TypeSelector::paintNode(
    QPainter* painter,
    const OptType& type,
    const Path& path,
    const NodeLayout& layout,
    const QFont& font,
    const QPalette& palette) const
{
    const QString name = type.simplex
        ? simplexToString(*type.simplex)
        : QStringLiteral("--%1--").arg(en::Select_lowercase());
    QColor color = colorForKind(type.simplex ? type.simplex->kind : Kind::None);

    if (!isEnabled())
        color = color.darker(160);

    const QRect box_rect = layout.rect.adjusted(
        kHalfMargin * 2,
        kHalfMargin * 2,
        -kHalfMargin * 2,
        -kHalfMargin * 2);

    if ((hovered_path_ && *hovered_path_ == path) ||
        (!popup_->isHidden() && popup_->path == path))
    {
        painter->setPen(QPen(palette.color(QPalette::Highlight), 1.5));
    }
    else
        painter->setPen(QPen(color.darker(130), 1));

    painter->setBrush(color);
    painter->drawRoundedRect(box_rect, 4, 4);
    
    if (config_.outline != Color::None)
    {
        painter->setBrush(Qt::NoBrush);
        painter->setPen(QPen(loadColor(config_.outline), 2));
        painter->drawRoundedRect(
            box_rect.adjusted(-kHalfMargin, -kHalfMargin, kHalfMargin, kHalfMargin),
            kHalfMargin * 2,
            kHalfMargin * 2);
    }

    const QRect text_rect(
        box_rect.left() + kPadding,
        box_rect.top(),
        box_rect.width() - 2 * kPadding,
        box_rect.height());

    painter->setFont(config_.transformFont(font));

    painter->setPen(isEnabled() ? color.lighter(240) : palette.color(QPalette::Disabled, QPalette::Text));
    painter->drawText(text_rect, Qt::AlignVCenter | Qt::AlignLeft, name);

    for (size_t i = 0; i < type.arguments.size(); ++i)
    {
        Path subpath = path;
        subpath.push_back(i);
        paintNode(painter, type.arguments[i], subpath, layout.children[i], font, palette);
    }
}

} // namespace crucible::gui

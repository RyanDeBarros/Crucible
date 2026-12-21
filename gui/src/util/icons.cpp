#include <crucible/gui/util/icons.hpp>

#include <crucible/gui/util/logger_include.hpp>

#include <QIcon>

#include <stdexcept>

namespace crucible::gui
{

static std::unordered_map<Icon, std::unique_ptr<QIcon>> cached_icons;

std::ostream& operator<<(std::ostream& os, Icon icon)
{
    switch (icon)
    {
    case Icon::Apply:
        return os << "Apply";

    case Icon::BackArrow:
        return os << "Back Arrow";

    case Icon::Cancel:
        return os << "Cancel";

    case Icon::ClearLog:
        return os << "Clear Log";

    case Icon::Close:
        return os << "Close";

    case Icon::CollapseAll:
        return os << "Collapse All";

    case Icon::Delete:
        return os << "Delete";

    case Icon::DeleteAll:
        return os << "Delete All";

    case Icon::DragHandle:
        return os << "Drag Handle";

    case Icon::Edit:
        return os << "Edit";

    case Icon::EditEnum:
        return os << "Edit Enum";

    case Icon::EditStruct:
        return os << "Edit Struct";

    case Icon::ExpandAll:
        return os << "Expand All";

    case Icon::ExpandDown:
        return os << "Expand Down";

    case Icon::ExpandRight:
        return os << "Expand Right";

    case Icon::Filter:
        return os << "Filter";

    case Icon::NewModule:
        return os << "New Module";

    case Icon::Plus:
        return os << "Plus";

    case Icon::WordWrap:
        return os << "Word Wrap";

    default:
        return os << "<unknown #" << static_cast<int>(icon) << ">";
    }
}

static QIcon loadIconImpl(Icon icon)
{
    switch (icon)
    {
    case Icon::Apply:
        return QIcon(QStringLiteral(":/icons/apply"));

    case Icon::BackArrow:
        return QIcon(QStringLiteral(":/icons/back_arrow"));

    case Icon::Cancel:
        return QIcon(QStringLiteral(":/icons/cancel"));

    case Icon::ClearLog:
        return QIcon(QStringLiteral(":/icons/clear_log"));

    case Icon::Close:
        return QIcon(QStringLiteral(":/icons/close"));

    case Icon::CollapseAll:
        return QIcon(QStringLiteral(":/icons/collapse_all"));

    case Icon::Delete:
        return QIcon(QStringLiteral(":/icons/delete"));

    case Icon::DeleteAll:
        return QIcon(QStringLiteral(":/icons/delete_all"));

    case Icon::DragHandle:
        return QIcon(QStringLiteral(":/icons/drag_handle"));

    case Icon::Edit:
        return QIcon(QStringLiteral(":/icons/edit"));

    case Icon::EditEnum:
        return QIcon(QStringLiteral(":/icons/edit_enum"));

    case Icon::EditStruct:
        return QIcon(QStringLiteral(":/icons/edit_struct"));

    case Icon::ExpandAll:
        return QIcon(QStringLiteral(":/icons/expand_all"));

    case Icon::ExpandDown:
        return QIcon(QStringLiteral(":/icons/expand_down"));

    case Icon::ExpandRight:
        return QIcon(QStringLiteral(":/icons/expand_right"));

    case Icon::Filter:
        return QIcon(QStringLiteral(":/icons/filter"));

    case Icon::NewModule:
        return QIcon(QStringLiteral(":/icons/new_module"));

    case Icon::Plus:
        return QIcon(QStringLiteral(":/icons/plus"));

    case Icon::WordWrap:
        return QIcon(QStringLiteral(":/icons/word_wrap"));

    default:
    {
        LOG.warning(kApp) << "Unsupported icon \"" << icon << "\"";
        return {};
    }
    }
}

const QIcon& loadIcon(Icon icon)
{
    auto it = cached_icons.find(icon);
    if (it != cached_icons.end())
        return *it->second;
    else
    {
        return *cached_icons.emplace(
            icon,
            std::make_unique<QIcon>(loadIconImpl(icon))).first->second;
    }
}

} // crucible::gui

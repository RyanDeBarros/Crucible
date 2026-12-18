#include <crucible/gui/util/colors.hpp>

#include <crucible/gui/util/logger_include.hpp>

#include <QColor>
#include <QFile>
#include <QTextStream>

namespace crucible::gui
{

static std::unique_ptr<std::unordered_map<Color, QColor>> color_map;

static std::optional<Color> getColor(const QString& key)
{
    if (key == QStringLiteral("debug"))
        return Color::Debug;
    else if (key == QStringLiteral("info"))
        return Color::Info;
    else if (key == QStringLiteral("warning"))
        return Color::Warning;
    else if (key == QStringLiteral("error"))
        return Color::Error;
    else if (key == QStringLiteral("type.bool"))
        return Color::Type_Bool;
    else if (key == QStringLiteral("type.int"))
        return Color::Type_Int;
    else if (key == QStringLiteral("type.float"))
        return Color::Type_Float;
    else if (key == QStringLiteral("type.string"))
        return Color::Type_String;
    else if (key == QStringLiteral("type.pointer"))
        return Color::Type_Pointer;
    else if (key == QStringLiteral("type.enum"))
        return Color::Type_Enum;
    else if (key == QStringLiteral("type.list"))
        return Color::Type_List;
    else if (key == QStringLiteral("type.set"))
        return Color::Type_Set;
    else if (key == QStringLiteral("type.map"))
        return Color::Type_Map;
    else if (key == QStringLiteral("type.struct"))
        return Color::Type_Struct;
    else if (key == QStringLiteral("type.joker"))
        return Color::Type_Joker;
    else if (key == QStringLiteral("type.unselected"))
        return Color::Type_Unselected;
    else if (key == QStringLiteral("separator"))
        return Color::Separator;
    else if (key == QStringLiteral("selected-outline"))
        return Color::SelectedOutline;
    else if (key == QStringLiteral("hover"))
        return Color::Hover;
    else
        return std::nullopt;
}

static void loadColors()
{
    if (color_map)
        return;

    color_map = std::make_unique<std::unordered_map<Color, QColor>>();

    QFile variables_file(QStringLiteral(":/style/dark.vars"));

    if (!variables_file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        LOG.error(kApp) << "Cannot load color stylesheet";
        return;
    }

    QTextStream variables_stream(&variables_file);

    while (!variables_stream.atEnd())
    {
        auto line = variables_stream.readLine().trimmed();

        if (line.isEmpty() || line.startsWith('#'))
            continue;

        auto const separator = line.indexOf('=');

        if (separator < 0)
            continue;

        auto const key = line.left(separator).trimmed();
        auto const value = line.mid(separator + 1).trimmed();

        if (auto color = getColor(key))
            color_map->emplace(*color, QColor(value));
    }
}

QColor loadColor(Color color)
{
    loadColors();
    return (*color_map)[color];
}

} // crucible::gui

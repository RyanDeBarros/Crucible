#include <crucible/gui/util/repr.hpp>

#include <crucible/core/typing/enum_registry.hpp>
#include <crucible/core/typing/struct_registry.hpp>
#include <crucible/core/typing/type.hpp>

#include <QTextStream>

namespace crucible::gui
{

QString hexToString(size_t num)
{
    return QString::fromStdString(std::format("0x{:08X}", num));
}

QString typeToString(EnumsReadView enums, StructsReadView structs, const core::typing::Type& type)
{
    const auto simplex = type.simplex();
    const size_t argcount = simplex.argcount();

    if (argcount == 0)
        return simplexToString(enums, structs, simplex);
    else
    {
        QTextStream name;
        name << simplexToString(enums, structs, simplex) << QStringLiteral("[");
        for (size_t i = 0; i < argcount; ++i)
        {
            name << typeToString(enums, structs, type.underlying(i));
            if (i + 1 < argcount)
                name << QStringLiteral(", ");
        }
        name << simplexToString(enums, structs, simplex) << QStringLiteral("]");
        return name.readAll();
    }
}

QString typeToString(const core::typing::Type& type)
{
    return typeToString(
        core::typing::gEnumRegistry.read()(),
        core::typing::gStructRegistry.read()(),
        type);
}

static QString builtin_repr(const core::typing::Kind kind)
{
    switch (kind)
    {
    case core::typing::Kind::Bool:
        return QStringLiteral("bool");

    case core::typing::Kind::Int:
        return QStringLiteral("int");

    case core::typing::Kind::Float:
        return QStringLiteral("float");

    case core::typing::Kind::String:
        return QStringLiteral("string");

    case core::typing::Kind::Pointer:
        return QStringLiteral("pointer");

    case core::typing::Kind::List:
        return QStringLiteral("list");

    case core::typing::Kind::Set:
        return QStringLiteral("set");

    case core::typing::Kind::Map:
        return QStringLiteral("map");

    case core::typing::Kind::Joker:
        return QStringLiteral("joker");

    default:
        throw std::runtime_error("Unsupported or user type");
    }
}

QString simplexToString(EnumsReadView enums, StructsReadView structs, const core::typing::Simplex simplex)
{
    switch (simplex.kind)
    {
    case core::typing::Kind::Enum:
        return QString::fromStdString(enums.enum_title(simplex.user));

    case core::typing::Kind::Struct:
        return QString::fromStdString(structs.struct_title(simplex.user));

    default:
        return builtin_repr(simplex.kind);
    }
}

QString simplexToString(const core::typing::Simplex simplex)
{
    return simplexToString(
        core::typing::gEnumRegistry.read()(),
        core::typing::gStructRegistry.read()(),
        simplex);
}

bool reservedTypeName(const QString& name)
{
    return name == builtin_repr(core::typing::Kind::Bool)
        || name == builtin_repr(core::typing::Kind::Int)
        || name == builtin_repr(core::typing::Kind::Float)
        || name == builtin_repr(core::typing::Kind::String)
        || name == builtin_repr(core::typing::Kind::List)
        || name == builtin_repr(core::typing::Kind::Set)
        || name == builtin_repr(core::typing::Kind::Map)
        || name == builtin_repr(core::typing::Kind::Joker);
}

bool validCharactersInTypeName(const QString& name)
{
    for (QChar c : name)
    {
        if (c == QChar('[') ||
            c == QChar(']') ||
            c == QChar('*'))
        {
            return false;
        }
    }

    return true;
}

} // crucible::gui

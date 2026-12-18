#pragma once

class QColor;

namespace crucible::gui
{

enum class Color
{
    None,

    Debug,
    Info,
    Warning,
    Error,

    Type_Bool,
    Type_Int,
    Type_Float,
    Type_String,
    Type_Pointer,
    Type_List,
    Type_Set,
    Type_Map,
    Type_Struct,
    Type_Enum,
    Type_Joker,
    Type_Unselected,

    Separator,
    SelectedOutline,
    Hover,
};

extern QColor loadColor(Color color);

} // crucible::gui

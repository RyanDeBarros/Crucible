#pragma once

class QFrame;
class QHBoxLayout;
class QVBoxLayout;
class QWidget;

namespace crucible::gui
{

extern QFrame* addSeparator(QHBoxLayout& layout, unsigned int thickness = 1);
extern QFrame* addSeparator(QVBoxLayout& layout, unsigned int thickness = 1);

} // crucible::gui

#pragma once

class QFrame;
class QHBoxLayout;
class QVBoxLayout;
class QWidget;

namespace crucible::gui
{

extern QFrame* addSeparator(QWidget& parent, QHBoxLayout& layout, unsigned int thickness = 1);
extern QFrame* addSeparator(QWidget& parent, QVBoxLayout& layout, unsigned int thickness = 1);

} // crucible::gui

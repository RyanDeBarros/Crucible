#pragma once

#include <QWidget>

namespace crucible::gui
{

class ModuleEditor;

class ModuleInspectorPanel
    : public QWidget
{
    ModuleEditor* editor_ = nullptr;

public:
    explicit ModuleInspectorPanel(QWidget* parent = nullptr);
};

} // crucible::gui

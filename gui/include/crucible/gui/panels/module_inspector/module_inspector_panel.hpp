#pragma once

#include <QWidget>

namespace crucible::gui
{

class ModuleInspectorControls;

class ModuleInspectorPanel
    : public QWidget
{
    ModuleInspectorControls* controls_ = nullptr;

public:
    explicit ModuleInspectorPanel(QWidget* parent = nullptr);

private:
    void newModule();
    void editStructs();
    void editEnums();
};

} // crucible::gui

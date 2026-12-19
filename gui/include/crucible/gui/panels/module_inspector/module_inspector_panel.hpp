#pragma once

#include <crucible/core/modules/module_id.hpp>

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

    void selectModule(core::modules::ModuleId mod);
};

} // crucible::gui

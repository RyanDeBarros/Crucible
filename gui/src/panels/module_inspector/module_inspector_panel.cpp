#include <crucible/gui/panels/module_inspector/module_inspector_panel.hpp>

#include <crucible/gui/panels/module_inspector/module_editor.hpp>
#include <crucible/gui/panels/module_inspector/module_inspector_controls.hpp>

#include <crucible/gui/util/layout_helpers.hpp>

#include <QVBoxLayout>

namespace crucible::gui
{

ModuleInspectorPanel::ModuleInspectorPanel(QWidget* parent)
    : QWidget(parent)
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    auto* controls = new ModuleInspectorControls(this);
    layout->addWidget(controls);

    addSeparator(*layout);

    editor_ = new ModuleEditor(this);
    layout->addWidget(editor_);

    layout->addStretch();
}

void ModuleInspectorPanel::selectModule(core::modules::ModuleId mod)
{
    if (mod != core::modules::ModuleId{})
        editor_->assignModule(mod);
    else
        editor_->unassignModule();
}

} // crucible::gui

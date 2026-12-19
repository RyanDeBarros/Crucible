#include <crucible/gui/panels/module_inspector/module_inspector_controls.hpp>

#include <crucible/gui/dialogs/edit_enums_dialog.hpp>
#include <crucible/gui/dialogs/edit_structs_dialog.hpp>
#include <crucible/gui/dialogs/new_module_dialog.hpp>

#include <crucible/gui/util/icons.hpp>
#include <crucible/gui/util/layout_helpers.hpp>

#include <QHBoxLayout>
#include <QToolButton>

#include <generated/strings.h>

namespace crucible::gui
{

ModuleInspectorControls::ModuleInspectorControls(QWidget* parent)
    : QWidget(parent)
{
    auto* controls_layout = new QHBoxLayout(this);
    controls_layout->setContentsMargins(4, 2, 4, 2);

    auto* new_module_button = new QToolButton(this);
    new_module_button->setIcon(loadIcon(Icon::NewModule));
    new_module_button->setToolTip(en::ModuleInspector.NewModule());
    connect(new_module_button, &QToolButton::clicked, this, &ModuleInspectorControls::newModule);
    controls_layout->addWidget(new_module_button);

    addSeparator(*controls_layout);

    auto* edit_struct_button = new QToolButton(this);
    edit_struct_button->setIcon(loadIcon(Icon::EditStruct));
    edit_struct_button->setToolTip(en::ModuleInspector.EditStructs());
    connect(edit_struct_button, &QToolButton::clicked, this, &ModuleInspectorControls::editStructs);
    controls_layout->addWidget(edit_struct_button);

    auto* edit_enum_button = new QToolButton(this);
    edit_enum_button->setIcon(loadIcon(Icon::EditEnum));
    edit_enum_button->setToolTip(en::ModuleInspector.EditEnums());
    connect(edit_enum_button, &QToolButton::clicked, this, &ModuleInspectorControls::editEnums);
    controls_layout->addWidget(edit_enum_button);

    controls_layout->addStretch();
}

void ModuleInspectorControls::newModule()
{
    NewModuleDialog dialog(this);
    dialog.exec();
}

void ModuleInspectorControls::editStructs()
{
    EditStructsDialog dialog(this);
    dialog.exec();
}

void ModuleInspectorControls::editEnums()
{
    EditEnumsDialog dialog(this);
    dialog.exec();
}

} // crucible::gui

#include <crucible/gui/panels/ram/ram_panel.hpp>

#include <crucible/gui/dialogs/edit_enums_dialog.hpp>
#include <crucible/gui/dialogs/edit_structs_dialog.hpp>
#include <crucible/gui/dialogs/new_module_dialog.hpp>

#include <crucible/gui/panels/ram/ram_controls.hpp>

#include <crucible/gui/panels/ram/ram_grid.hpp>

#include <crucible/gui/util/layout_helpers.hpp>
#include <crucible/gui/util/logger_include.hpp>

#include <QFrame>
#include <QVBoxLayout>

namespace crucible::gui
{

RamPanel::RamPanel(QWidget* parent)
    : QWidget(parent)
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    controls_ = new RamControls();

    layout->addWidget(controls_);
    addSeparator(*layout);

    grid_ = new RamGrid();
    layout->addWidget(grid_);

    layout->addStretch();

    connect(controls_, &RamControls::newModule, this, &RamPanel::newModule);
    connect(controls_, &RamControls::editStructs, this, &RamPanel::editStructs);
    connect(controls_, &RamControls::editEnums, this, &RamPanel::editEnums);
}

void RamPanel::newModule()
{
    NewModuleDialog dialog(this);
    dialog.exec();
}

void RamPanel::editStructs()
{
    EditStructsDialog dialog(this);
    dialog.exec();
}

void RamPanel::editEnums()
{
    EditEnumsDialog dialog(this);
    dialog.exec();
}

} // crucible::gui

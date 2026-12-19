#include <crucible/gui/panels/ram/ram_panel.hpp>

#include <crucible/gui/dialogs/edit_enums_dialog.hpp>
#include <crucible/gui/dialogs/edit_structs_dialog.hpp>
#include <crucible/gui/dialogs/new_module_dialog.hpp>

#include <crucible/gui/panels/ram/ram_controls.hpp>
#include <crucible/gui/panels/ram/ram_grid.hpp>

#include <crucible/gui/panels/module_inspector/module_inspector_panel.hpp>

#include <crucible/gui/util/layout_helpers.hpp>
#include <crucible/gui/util/logger_include.hpp>
#include <crucible/gui/util/reg_views.hpp>

#include <QFrame>
#include <QVBoxLayout>

namespace crucible::gui
{

class RamObserver
    : public core::RegistryObserver<core::modules::ModuleRegistry>
{
    using Super = core::RegistryObserver<core::modules::ModuleRegistry>;

    RamGrid& grid_;

public:
    RamObserver(ModulesWriteView view, RamGrid& grid)
        : Super(view)
        , grid_(grid)
    {
    }

    virtual void on_create(Handle handle, const Element& created)
    {
        grid_.addModule(created);
    }

    virtual void on_modify(Handle handle, const Element& modified)
    {
        grid_.updateModuleInfo(modified);
    }

    virtual void on_remove(Handle handle)
    {
        grid_.removeModule(handle);
    }

    virtual void on_clear()
    {
        grid_.clear();
    }
};

RamPanel::RamPanel(QWidget* parent)
    : RamPanelBase(parent)
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    controls_ = new RamControls();

    layout->addWidget(controls_);
    addSeparator(*layout);

    grid_ = new RamGrid();
    connect(grid_, &RamGrid::moduleSelected, this, &RamPanel::moduleSelected);

    layout->addWidget(grid_);

    observer_ = std::make_unique<RamObserver>(core::modules::gModuleRegistry.write()(), *grid_);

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

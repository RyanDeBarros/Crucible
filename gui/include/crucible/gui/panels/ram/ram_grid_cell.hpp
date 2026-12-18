#pragma once

#include <crucible/gui/util/reg_view.hpp>

#include <crucible/core/modules/module_id.hpp>

#include <QFrame>

namespace crucible::gui
{

class ModuleInfoCell;

class RamGridCell
    : public QFrame
{
    Q_OBJECT;

public:
    using ModId = core::modules::ModuleId;

private:
    ModuleInfoCell* info_;

public:
    explicit RamGridCell(const ModulesReadView& view, ModId module, QWidget* parent = nullptr);

signals:
    void clicked(ModId module);

public:
    const ModuleInfoCell& info() const;
};

} // crucible::gui

#pragma once

#include <QFrame>

namespace crucible::core::modules
{

class Module;

} // crucible::core::modules

namespace crucible::gui
{

class ModuleInfoCell;

class RamGridCell
    : public QFrame
{
    Q_OBJECT;

private:
    ModuleInfoCell* info_;

public:
    explicit RamGridCell(const core::modules::Module& module, QWidget* parent = nullptr);

signals:
    void clicked();

public:
    const ModuleInfoCell& info() const;
    ModuleInfoCell& info();
};

} // crucible::gui

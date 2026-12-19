#pragma once

#include <QWidget>

class QLabel;

namespace crucible::core::modules
{

struct Module;

} // crucible::core::modules

namespace crucible::gui
{

class ModuleInfoCell
    : public QWidget
{
    QLabel* name_ = nullptr;
    QLabel* id_ = nullptr;
    QLabel* type_ = nullptr;
    
public:
    explicit ModuleInfoCell(const core::modules::Module& module, QWidget* parent = nullptr);

public:
    void update(const core::modules::Module& module);
};

} // crucible::gui

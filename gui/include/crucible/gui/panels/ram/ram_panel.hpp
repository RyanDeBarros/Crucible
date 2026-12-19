#pragma once

#include <crucible/core/modules/module_registry.hpp>

#include <QWidget>

#include <memory>

namespace crucible::gui
{

class RamControls;
class RamGrid;

class RamObserver;

class RamPanelBase
    : public QWidget
{
    Q_OBJECT;

public:
    using QWidget::QWidget;

signals:
    void moduleSelected(core::modules::ModuleId mod);
};

class RamPanel
    : public RamPanelBase
{
    RamControls* controls_ = nullptr;
    RamGrid* grid_ = nullptr;

    std::unique_ptr<RamObserver> observer_;

public:
    explicit RamPanel(QWidget* parent = nullptr);

private:
    void newModule();
    void editStructs();
    void editEnums();
};

} // crucible::gui

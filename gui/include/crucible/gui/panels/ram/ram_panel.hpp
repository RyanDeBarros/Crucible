#pragma once

#include <memory>

#include <QWidget>

namespace crucible::gui
{

class RamControls;
class RamGrid;

class RamObserver;

class RamPanel
    : public QWidget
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

#pragma once

#include <QWidget>

namespace crucible::gui
{

class RamControls;
class RamGrid;

class RamPanel
    : public QWidget
{
    RamControls* controls_ = nullptr;
    RamGrid* grid_ = nullptr;

public:
    explicit RamPanel(QWidget* parent = nullptr);

private:
    void newModule();
    void editStructs();
    void editEnums();
};

} // crucible::gui

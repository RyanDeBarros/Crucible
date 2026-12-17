#pragma once

#include <QWidget>

namespace crucible::gui
{

class RamControls;

class RamPanel
    : public QWidget
{
    RamControls* controls_ = nullptr;

public:
    explicit RamPanel(QWidget* parent = nullptr);

private:
    void newModule();
    void editStructs();
    void editEnums();
};

} // crucible::gui

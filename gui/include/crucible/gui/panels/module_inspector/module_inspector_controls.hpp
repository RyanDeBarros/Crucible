#pragma once

#include <QWidget>

namespace crucible::gui
{

class ModuleInspectorControls
    : public QWidget
{
public:
    explicit ModuleInspectorControls(QWidget* parent = nullptr);

private:
    void newModule();
    void editStructs();
    void editEnums();
};

} // crucible::gui

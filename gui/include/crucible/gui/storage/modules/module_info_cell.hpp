#pragma once

#include <QWidget>

class QLabel;

namespace crucible::core::modules
{

class Module;

} // crucible::core::modules

namespace crucible::gui
{

class ModuleInfoCell
    : public QWidget
{
    Q_OBJECT;

private:
    QLabel* name_ = nullptr;
    QLabel* id_ = nullptr;
    QLabel* type_ = nullptr;
    
    bool pressed_ = false;

public:
    explicit ModuleInfoCell(const core::modules::Module& module, QWidget* parent = nullptr);

signals:
    void clicked();

public:
    void update(const core::modules::Module& module);

protected:
    void mousePressEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
};

} // crucible::gui

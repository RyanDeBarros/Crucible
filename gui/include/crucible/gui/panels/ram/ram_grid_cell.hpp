#pragma once

#include <QFrame>

namespace crucible::core::modules
{

struct Module;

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

    bool pressed_ = false;
    bool hovered_ = false;

public:
    explicit RamGridCell(const core::modules::Module& module, QWidget* parent = nullptr);

signals:
    void clicked();

public:
    const ModuleInfoCell& info() const;
    ModuleInfoCell& info();

protected:
    void enterEvent(QEnterEvent* event) override;
    void leaveEvent(QEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void paintEvent(QPaintEvent* event) override;
};

} // crucible::gui

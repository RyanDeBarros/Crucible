#pragma once

#include <crucible/gui/util/reg_view.hpp>

#include <crucible/core/modules/module_id.hpp>

#include <QWidget>

class QLabel;

namespace crucible::gui
{

class ModuleInfoCell
    : public QWidget
{
    Q_OBJECT;

public:
    using ModId = core::modules::ModuleId;

private:
    core::modules::ModuleId module_;

    QLabel* name_ = nullptr;
    QLabel* id_ = nullptr;
    QLabel* type_ = nullptr;
    
    bool pressed_ = false;

public:
    explicit ModuleInfoCell(const ModulesReadView& view, ModId module, QWidget* parent = nullptr);

signals:
    void clicked(ModId module);

public:
    ModId module() const;

protected:
    void mousePressEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
};

} // crucible::gui

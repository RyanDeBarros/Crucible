#pragma once

#include <crucible/gui/util/reg_view.hpp>

#include <crucible/core/modules/module_id.hpp>

#include <QWidget>

class QGridLayout;
class QScrollArea;

namespace crucible::gui
{

class RamGridCell;

class RamGrid
    : public QWidget
{
    Q_OBJECT;

private:
    using ModId = core::modules::ModuleId;

    QScrollArea* scroll_area_;
    QWidget* container_;
    QGridLayout* layout_;

    QList<RamGridCell*> cells_;
    QHash<ModId, RamGridCell*> cell_lut_;

    int cell_size_ = 160;

public:
    explicit RamGrid(QWidget* parent = nullptr);

signals:
    void moduleSelected(ModId module);

public:
    void addModule(const ModulesReadView& view, ModId module);
    void removeModule(ModId module);
    void clear();

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    int calcColumnCount() const;
    void updateGrid();
    void zoom(int delta, const QPoint& viewportPosition);
};

} // crucible::gui

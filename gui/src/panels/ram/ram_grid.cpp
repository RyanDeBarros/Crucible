#include <crucible/gui/panels/ram/ram_grid.hpp>

#include <crucible/gui/panels/ram/ram_grid_cell.hpp>

#include <crucible/gui/storage/modules/module_info_cell.hpp>

#include <crucible/gui/util/logger_include.hpp>
#include <crucible/gui/util/repr.hpp>

#include <crucible/core/modules/module.hpp>

#include <QEvent>
#include <QGridLayout>
#include <QScrollArea>
#include <QScrollBar>
#include <QWheelEvent>

namespace crucible::gui
{

static constexpr int kMinCellSize = 90;
static constexpr int kMaxCellSize = 280;
static constexpr int kCellSizeStep = 10;
static constexpr int kCellSpacing = 8;
static constexpr int kGridMargin = 8;

RamGrid::RamGrid(QWidget* parent)
    : QWidget(parent)
{
    scroll_area_ = new QScrollArea();
    scroll_area_->setWidgetResizable(true);
    scroll_area_->setFrameShape(QFrame::NoFrame);

    container_ = new QWidget();

    layout_ = new QGridLayout(container_);
    layout_->setContentsMargins(kGridMargin, kGridMargin, kGridMargin, kGridMargin);

    layout_->setSpacing(kCellSpacing);
    layout_->setAlignment(Qt::AlignTop | Qt::AlignLeft);

    scroll_area_->setWidget(container_);

    auto* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->addWidget(scroll_area_);

    scroll_area_->viewport()->installEventFilter(this);
}

void RamGrid::addModule(const core::modules::Module& module)
{
    if (cell_lut_.contains(module.address))
    {
        LOG.warning(kModules) << "RamGrid add module info: address ("
            << hexToString(module.address).toStdString() << ") already present";
        return;
    }

    auto* cell = new RamGridCell(module, container_);

    cell->setFixedSize(cell_size_, cell_size_);

    connect(cell, &RamGridCell::clicked, this, [this, address = module.address]() {
        Q_EMIT moduleSelected(address);
    });

    cells_.append(cell);
    cell_lut_.insert(module.address, cell);

    updateGrid();
}

void RamGrid::updateModuleInfo(const core::modules::Module& module)
{
    if (auto it = cell_lut_.find(module.address); it != cell_lut_.end())
        it.value()->info().update(module);
    else
    {
        LOG.warning(kModules) << "RamGrid update module info: address ("
            << hexToString(module.address).toStdString() << ") not present";
    }
}

void RamGrid::removeModule(ModId module)
{
    auto* cell = cell_lut_.take(module);

    if (!cell)
        return;

    cells_.removeOne(cell);

    layout_->removeWidget(cell);
    delete cell;

    updateGrid();
}

void RamGrid::clear()
{
    for (auto* cell : cells_)
    {
        layout_->removeWidget(cell);
        delete cell;
    }

    cells_.clear();
    cell_lut_.clear();

    updateGrid();
}

bool RamGrid::eventFilter(QObject* watched, QEvent* event)
{
    if (watched == scroll_area_->viewport())
    {
        if (event->type() == QEvent::Resize)
            updateGrid();
        else if (event->type() == QEvent::Wheel)
        {
            auto* wheelEvent = static_cast<QWheelEvent*>(event);
            if (wheelEvent->modifiers() & Qt::ControlModifier)
            {
                zoom(wheelEvent->angleDelta().y(), wheelEvent->position().toPoint());
                wheelEvent->accept();
                return true;
            }
        }
    }

    return QWidget::eventFilter(watched, event);
}

int RamGrid::calcColumnCount() const
{
    return std::max(
        1,
        (scroll_area_->viewport()->width() - 2 * kGridMargin + kCellSpacing) / (cell_size_ + kCellSpacing));
}

void RamGrid::updateGrid()
{
    while (auto* item = layout_->takeAt(0))
        delete item;

    const int columns = calcColumnCount();
    const int rows = (cells_.size() + columns - 1) / columns;

    for (int i = 0; i < cells_.size(); ++i)
    {
        const int row = i / columns;
        const int col = i % columns;

        auto* cell = cells_[i];
        cell->setFixedSize(cell_size_, cell_size_);
        layout_->addWidget(cell, row, col);
    }

    const int contentWidth = kGridMargin * 2 + columns * cell_size_ + (columns - 1) * kCellSpacing;
    const int contentHeight = kGridMargin * 2 + rows * cell_size_ + std::max(0, rows - 1) * kCellSpacing;
    container_->setMinimumSize(contentWidth, contentHeight);
}

void RamGrid::zoom(int delta, const QPoint& viewport_pos)
{
    if (delta == 0 || cells_.isEmpty())
        return;

    const int direction = delta > 0 ? 1 : -1;
    const int new_size = std::clamp(cell_size_ + direction * kCellSizeStep, kMinCellSize, kMaxCellSize);

    if (new_size == cell_size_)
        return;

    const int old_columns = calcColumnCount();
    const int content_x = viewport_pos.x() + scroll_area_->horizontalScrollBar()->value();
    const int content_y = viewport_pos.y() + scroll_area_->verticalScrollBar()->value();

    const int local_x = content_x - kGridMargin;
    const int local_y = content_y - kGridMargin;
    const int old_pitch = cell_size_ + kCellSpacing;

    const int col = std::max(0, local_x / old_pitch);
    const int row = std::max(0, local_y / old_pitch);
    const int anchor_index = std::min(row * old_columns + col, static_cast<int>(cells_.size()) - 1);

    const double fraction_x = std::clamp((local_x - col * old_pitch) / static_cast<double>(cell_size_), 0.0, 1.0);
    const double fraction_y = std::clamp((local_y - row * old_pitch) / static_cast<double>(cell_size_), 0.0, 1.0);

    cell_size_ = new_size;

    updateGrid();

    const int new_columns = calcColumnCount();

    const int new_col = anchor_index % new_columns;
    const int new_row = anchor_index / new_columns;

    const int new_pitch = cell_size_ + kCellSpacing;

    const int target_x = kGridMargin + new_col * new_pitch + static_cast<int>(fraction_x * cell_size_);
    const int target_y = kGridMargin + new_row * new_pitch + static_cast<int>(fraction_y * cell_size_);

    scroll_area_->horizontalScrollBar()->setValue(target_x - viewport_pos.x());
    scroll_area_->verticalScrollBar()->setValue(target_y - viewport_pos.y());
}

} // crucible::gui

#include <crucible/gui/panels/ram/ram_grid_cell.hpp>

#include <crucible/gui/storage/modules/module_info_cell.hpp>

#include <QVBoxLayout>

namespace crucible::gui
{

RamGridCell::RamGridCell(const core::modules::Module& module, QWidget* parent)
    : QFrame(parent)
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);

    info_ = new ModuleInfoCell(module, this);
    connect(info_, &ModuleInfoCell::clicked, this, &RamGridCell::clicked);
    layout->addWidget(info_, 0, Qt::AlignCenter);

    setFrameShape(QFrame::StyledPanel);

    setCursor(Qt::PointingHandCursor);
    setAttribute(Qt::WA_Hover);

    // TODO use stylesheets or setOutline() + Color
    setStyleSheet(R"(
        QFrame#RamGridCell {
            background-color: #30343B;
            border: 1px solid #454B55;
            border-radius: 5px;
        }

        QFrame#RamGridCell:hover {
            background-color: #3B4655;
            border: 1px solid #5599DD;
        }
    )");
}

const ModuleInfoCell& RamGridCell::info() const
{
    return *info_;
}

ModuleInfoCell& RamGridCell::info()
{
    return *info_;
}

} // crucible::gui

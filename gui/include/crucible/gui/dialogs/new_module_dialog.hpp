#pragma once

#include <crucible/gui/util/modal_dialog.hpp>

class QFormLayout;
class QLineEdit;
class QStackedWidget;

namespace crucible::gui
{

class DataEntryWidget;
class TypeSelector;

class NewModuleDialog
    : public ModalDialog
{
    Q_OBJECT;

private:
    QLineEdit* title_ = nullptr;
    TypeSelector* type_ = nullptr;
    QStackedWidget* data_entry_holder_ = nullptr;
    DataEntryWidget* data_entry_ = nullptr;

public:
    explicit NewModuleDialog(QWidget* parent = nullptr);

private:
    QFormLayout* initHeader();
};

} // crucible::gui

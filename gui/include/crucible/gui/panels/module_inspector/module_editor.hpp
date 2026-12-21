#pragma once

#include <crucible/core/modules/module_id.hpp>

#include <QWidget>

class QLineEdit;
class QStackedWidget;

namespace crucible::gui
{

class DataEntryWidget;
class TypeSelector;
struct ModuleEditorObserver;

class ModuleEditor
    : public QWidget
{
    friend struct ModuleEditorObserver;

    QLineEdit* name_ = nullptr;
    QLineEdit* address_ = nullptr;
    TypeSelector* type_ = nullptr;
    DataEntryWidget* data_entry_ = nullptr;
    QStackedWidget* data_entry_holder_ = nullptr;
    core::modules::ModuleId module_{};

public:
    explicit ModuleEditor(QWidget* parent = nullptr);

    void assignModule(core::modules::ModuleId module);
    void unassignModule();

private:
    void applyChanges();
    void revertChanges();
};

} // crucible::gui

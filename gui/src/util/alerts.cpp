#include <crucible/gui/util/alerts.hpp>

#include <QMessageBox>

#include <generated/strings.h>

namespace crucible::gui::alerts
{

void cannotApplyChanges(QWidget& parent, const QString& description)
{
    QMessageBox::critical(
        &parent,
        en::Dialog.CannotApplyChanges(),
        description,
        QMessageBox::Ok,
        QMessageBox::Ok);
}

} // crucible::gui::alerts

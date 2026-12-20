#include <crucible/gui/storage/data_entry/string_data_entry.hpp>

#include <crucible/gui/util/logger_include.hpp>

#include <crucible/core/typing/payloads.hpp>

#include <QLineEdit>
#include <QVBoxLayout>

namespace crucible::gui
{

StringDataEntry::StringDataEntry(QWidget* parent)
    : DataEntryWidget(Type::make_string(), parent)
{
    line_edit_ = new QLineEdit(this);

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addWidget(line_edit_);
    layout->addStretch();

    connect(line_edit_, &QLineEdit::editingFinished, this, &DataEntryWidget::editingFinished);
}

reflector::box StringDataEntry::makePayload() const
{
    return reflector::make_box<core::typing::StringPayload>(line_edit_->text().toStdString());
}

void StringDataEntry::setData(StorageState state, const reflector::box& payload)
{
    if (auto* pld = payload.as<core::typing::StringPayload>())
        setData(state, *pld);
    else
        LOG.error(kModules) << "Cannot pass non-string payload to string data entry";
}

void StringDataEntry::setData(StorageState state, const core::typing::StringPayload& payload)
{
    QSignalBlocker blocker(this);
    line_edit_->setText(QString::fromStdString(payload.value));
}

} // crucible::gui

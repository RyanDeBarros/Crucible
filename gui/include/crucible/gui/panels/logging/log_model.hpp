#pragma once

#include <crucible/gui/panels/logging/log_column.hpp>

#include <QAbstractTableModel>

namespace crucible::core
{

class Logger;
class LogStoreFilter;
struct LogLevelMask;

} // crucible::core

namespace crucible::gui
{

class LogModelRefreshCallback;

class LogModel
    : public QAbstractTableModel
{
    friend class LogModelRefreshCallback;

private:
    core::Logger& logger_;
    std::unique_ptr<core::LogStoreFilter> filter_;
    LogColumnMask column_mask_;

public:
    explicit LogModel(core::Logger& logger, QObject* parent = nullptr);

    int rowCount(const QModelIndex& parent = {}) const override;
    int columnCount(const QModelIndex& parent = {}) const override;

    QVariant data(const QModelIndex& index, int role) const override;

    void refresh();
    void setLevelFilter(core::LogLevelMask mask);
    void clear();
};

} // crucible::gui

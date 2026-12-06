#include <crucible/gui/panels/logging/log_model.hpp>

#include <crucible/gui/panels/logging/log_categories.hpp>
#include <crucible/gui/panels/logging/log_column.hpp>

#include <crucible/gui/util/colors.hpp>

#include <QBrush>
#include <QDateTime>

namespace crucible::gui
{

class LogModelRefreshCallback
    : public core::LogRefreshCallback
{
private:
    LogModel& model_;

public:
    explicit LogModelRefreshCallback(LogModel& model);

    void before_append(std::size_t row) override;
    void after_append() override;
};

LogModelRefreshCallback::LogModelRefreshCallback(LogModel& model)
    : model_(model)
{
}

void LogModelRefreshCallback::before_append(std::size_t row)
{
    model_.beginInsertRows({}, static_cast<int>(row), static_cast<int>(row));
}

void LogModelRefreshCallback::after_append()
{
    model_.endInsertRows();
}

LogModel::LogModel(core::Logger& logger, QObject* parent)
    : QAbstractTableModel(parent)
    , logger_(logger)
{
    setLevelFilter(core::LogLevelMask::full());
}

int LogModel::rowCount(const QModelIndex& parent) const
{
    return parent.isValid() ? 0 : static_cast<int>(filter_->size());
}

int LogModel::columnCount(const QModelIndex& parent) const
{
    return parent.isValid() ? 0 : LogColumn::_Count;
}

QVariant LogModel::data(const QModelIndex& index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= static_cast<int>(filter_->size()))
        return {};

    // lock logger for [] query
    auto entries = logger_.lock_entries();
    const auto& entry = (*filter_)[index.row()];

    if (role == Qt::DisplayRole)
    {
        switch (index.column())
        {
        case LogColumn::Timestamp:
        {
            const auto timestamp = std::chrono::system_clock::to_time_t(entry.timestamp);
            return QDateTime::fromSecsSinceEpoch(timestamp).toString("HH:mm:ss.zzz");
        }

        case LogColumn::Level:
            switch (entry.level)
            {
            case core::LogLevel::Debug:
                return "DEBUG";

            case core::LogLevel::Info:
                return "INFO";

            case core::LogLevel::Warning:
                return "WARNING";

            case core::LogLevel::Error:
                return "ERROR";

            default:
                return {};
            }

        case LogColumn::Category:
            return QString::fromStdString(entry.category.text);

        case LogColumn::Message:
            return QString::fromStdString(entry.message);
        }
    }

    if (role == Qt::ForegroundRole)
    {
        switch (index.column())
        {
        case LogColumn::Timestamp:
            return QBrush(QColor(130, 130, 130));

        case LogColumn::Level:
        {
            switch (entry.level)
            {
            case core::LogLevel::Debug:
                return QBrush(loadColor(Color::Debug));

            case core::LogLevel::Info:
                return QBrush(loadColor(Color::Info));

            case core::LogLevel::Warning:
                return QBrush(loadColor(Color::Warning));

            case core::LogLevel::Error:
                return QBrush(loadColor(Color::Error));

            default:
                return {};
            }
        }

        case LogColumn::Category:
            return QBrush(logCategoryColor(entry.category));

        default:
            return {};
        }
    }
    
    if (role == Qt::ToolTipRole && index.column() == LogColumn::Message)
        return QString::fromStdString(entry.message);

    return {};
}

void LogModel::refresh()
{
    // lock logger for refresh
    auto entries = logger_.lock_entries();

    if (filter_->invalidated())
    {
        beginResetModel();
        filter_->refresh();
        endResetModel();
        return;
    }

    LogModelRefreshCallback callback(*this);
    filter_->refresh(&callback);
}

void LogModel::setLevelFilter(core::LogLevelMask mask)
{
    {
        auto entries = logger_.lock_entries();
        if (filter_ && filter_->mask() == mask)
            return;

        beginResetModel();
        filter_ = entries->filter(mask);
        endResetModel();
    }
}

void LogModel::clear()
{
    auto entries = logger_.lock_entries();

    beginResetModel();
    entries->clear();
    filter_->refresh();
    endResetModel();
}

} // crucible::gui

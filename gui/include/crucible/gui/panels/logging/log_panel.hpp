#pragma once

#include <QWidget>

class QTableView;
class QTimer;

namespace crucible::core
{

class Logger;
struct LogLevelMask;

} // crucible::core

namespace crucible::gui
{

struct LogColumnMask;
class LogControls;
class LogModel;

class LogPanel
    : public QWidget
{
    LogControls* controls_ = nullptr;
    LogModel* model_ = nullptr;
    QTableView* table_ = nullptr;
    QTimer* poll_timer_ = nullptr;

public:
    explicit LogPanel(core::Logger& logger, QWidget* parent = nullptr);

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

public:
    void setWordWrap(bool on);

private:
    void createLayout();
    void createTable();
    void initPoll();

    void refresh();

    void setLevelFilter(core::LogLevelMask mask);
    void setColumnFilter(LogColumnMask mask);
    void clearLog();
};

} // crucible::gui

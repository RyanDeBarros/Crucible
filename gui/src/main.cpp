#include <crucible/gui/main_window.hpp>

#include <crucible/gui/app_data.hpp>

#include <crucible/gui/panels/preferences/preferences.hpp>

#include <crucible/gui/util/logger_include.hpp>
#include <crucible/gui/util/stylesheet.hpp>

#include <QApplication>

namespace crucible::gui
{

static void messageHandler(QtMsgType type, const QMessageLogContext& context, const QString& msg)
{
    switch (type)
    {
    case QtDebugMsg:
        LOG.debug(kQt) << (context.file ? context.file : "") << ':'
            << QString::number(context.line).toStdString() << ' ' << msg.toStdString();
        break;
    case QtInfoMsg:
        LOG.info(kQt) << (context.file ? context.file : "") << ':'
            << QString::number(context.line).toStdString() << ' ' << msg.toStdString();
        break;
    case QtWarningMsg:
        LOG.warning(kQt) << (context.file ? context.file : "") << ':'
            << QString::number(context.line).toStdString() << ' ' << msg.toStdString();
        break;
    case QtCriticalMsg:
        [[fallthrough]];
    case QtFatalMsg:
        LOG.error(kQt) << (context.file ? context.file : "") << ':'
            << QString::number(context.line).toStdString() << ' ' << msg.toStdString();
        break;
    }
}

static int run(int argc, char* argv[])
{
    LOG.debug(kApp) << "Initializing Crucible application...";

    AppData app_data;

    app_data.load();

    qInstallMessageHandler(messageHandler);

    QApplication app(argc, argv);
    app.setApplicationName("Crucible");
    app.setOrganizationName("Ryan de Barros");

    LOG.debug(kApp) << "Loading stylesheet...";
    app.setStyleSheet(loadStyleSheet(StyleSheet::MainWindow));

    PREFS.loadSettings();

    LOG.debug(kApp) << "Initializing window...";
    MainWindow main_window;
    main_window.show();

    LOG.debug(kApp) << "Starting Crucible application...";
    int code = app.exec();

    app_data.save();

    return code;
}

} // crucible::gui

int main(int argc, char* argv[])
{
    return crucible::gui::run(argc, argv);
}

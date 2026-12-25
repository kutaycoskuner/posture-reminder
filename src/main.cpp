// ----------------------------------------------------------------------------------------
//   author          : Kutay Coskuner
//   ai-contributors : Claude Opus 5.6 (claude-opus-5-6)
//   last update     : 2026-12-25
//   disclaimer      : Provided as is, without warranty of any kind; use at your own risk.
//                     Check outputs before relying on them.
// ----------------------------------------------------------------------------------------
// main.cpp -- starts the posture reminder: one copy per user, living in the tray.
//
// Run: posture-reminder

#include "ui/tray_app.h"

#include <QApplication>
#include <QCommandLineParser>
#include <QDir>
#include <QLockFile>
#include <QMessageBox>
#include <QPalette>
#include <QStandardPaths>
#include <QStyleHints>

namespace {
/// The dark look of the settings window and the tray menu: alternum's colours. They are set
/// only here; the stylesheet in settings_window.cpp refers to them as palette(...).
void applyTheme()
{
    QApplication::setStyle("Fusion");  // the same look on every system
#if QT_VERSION >= QT_VERSION_CHECK(6, 8, 0)
    QGuiApplication::styleHints()->setColorScheme(Qt::ColorScheme::Dark);  // dark title bar
#endif
    const QColor background(0x12, 0x12, 0x12), raised(0x20, 0x20, 0x20), line(0x2c, 0x2c, 0x2c);
    const QColor text(0xeb, 0xf4, 0xf1), dimmed(0x8a, 0x8f, 0x8e), accent(0x06, 0xb4, 0xba);
    QPalette palette(text, raised, line, background, line, text, text, background, background);
    palette.setColor(QPalette::PlaceholderText, dimmed);
    palette.setColor(QPalette::Highlight, accent);
    palette.setColor(QPalette::HighlightedText, background);
    QApplication::setPalette(palette);
}
}  // namespace

int main(int argc, char *argv[])
{
#ifdef Q_OS_LINUX
    // Wayland doesn't let an app choose where its windows go; XWayland does.
    if (qEnvironmentVariableIsSet("WAYLAND_DISPLAY") && qEnvironmentVariableIsSet("DISPLAY")
        && !qEnvironmentVariableIsSet("QT_QPA_PLATFORM"))
        qputenv("QT_QPA_PLATFORM", "xcb");
#endif

    QApplication app(argc, argv);
    QApplication::setApplicationName("posture-reminder");
    QApplication::setApplicationDisplayName("Posture Reminder");
    QApplication::setApplicationVersion(POSTURE_VERSION);
    QApplication::setQuitOnLastWindowClosed(false);  // the tray keeps it alive

    QCommandLineParser parser;
    parser.setApplicationDescription("Flashes a posture reminder on the screen; lives in the tray.");
    parser.addHelpOption();
    parser.addVersionOption();
    parser.process(app);

    applyTheme();

    const QDir folder(QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation));
    folder.mkpath(".");

    // Two copies would mean two icons and double reminders. Only another running copy
    // blocks the start; an unwritable folder doesn't.
    QLockFile lock(folder.filePath("running.lock"));
    lock.setStaleLockTime(0);  // only a crashed owner makes it stale, never its age
    if (!lock.tryLock() && lock.error() == QLockFile::LockFailedError) {
        QMessageBox::information(nullptr, QString(),
                                 "Posture Reminder is already running. Look for its icon in the tray.");
        return 0;
    }

    TrayApp tray(folder.filePath("settings.ini"));
    return app.exec();
}

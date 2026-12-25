// ----------------------------------------------------------------------------------------
//   author          : Kutay Coskuner
//   ai-contributors : Claude Opus 5.6 (claude-opus-5-6)
//   last update     : 2026-12-25
//   disclaimer      : Provided as is, without warranty of any kind; use at your own risk.
//                     Check outputs before relying on them.
// ----------------------------------------------------------------------------------------
// tray_app.cpp -- see tray_app.h.

#include "ui/tray_app.h"

#include "core/autostart.h"
#include "ui/settings_window.h"

#include <QApplication>
#include <QFile>
#include <QMessageBox>
#include <QTime>

namespace {
// At login the app can start before the taskbar or panel; wait this long for a tray.
constexpr int kTrayWaitMs = 15'000;
}  // namespace

TrayApp::TrayApp(const QString &settingsPath)
    : m_settingsPath(settingsPath)
    , m_settings(loadSettings(settingsPath))
    , m_active(m_settings.autoStart)
    , m_iconOn(":/icons/app.png")
    , m_iconOff(m_iconOn.pixmap(64, QIcon::Disabled))
{
#ifdef Q_OS_MACOS
    m_iconOn.setIsMask(true);  // the menu bar colours it for light and dark
    m_iconOff.setIsMask(true);
#endif
    m_timer.setTimerType(Qt::VeryCoarseTimer);  // whole seconds: the cheapest wake-ups
    connect(&m_timer, &QTimer::timeout, this, [this] {
        m_overlay.flash(m_settings);
        showTime();
    });

    buildMenu();
    m_tray.setContextMenu(&m_menu);
    connect(&m_tray, &QSystemTrayIcon::activated, this, [this](QSystemTrayIcon::ActivationReason reason) {
        if (reason == QSystemTrayIcon::DoubleClick)
            openSettings();
    });
    restart();
    m_tray.show();

    if (!QFile::exists(m_settingsPath))
        openSettings();
    if (!QSystemTrayIcon::isSystemTrayAvailable()) {
        QTimer::singleShot(kTrayWaitMs, this, [this] {
            if (QSystemTrayIcon::isSystemTrayAvailable())
                return;
            // No tray to quit from, so closing the settings window has to do it.
            QApplication::setQuitOnLastWindowClosed(true);
            openSettings();
            m_window->setWindowTitle("Settings (no tray found: closing this window quits)");
        });
    }
}

void TrayApp::buildMenu()
{
    m_activeAction = m_menu.addAction("Active");
    m_activeAction->setCheckable(true);
    connect(m_activeAction, &QAction::triggered, this, &TrayApp::setActive);
    m_menu.addAction("Show now", this, [this] { m_overlay.flash(m_settings); });
    m_menu.addAction("Settings", this, &TrayApp::openSettings);
    QAction *login = m_menu.addAction("Start at login");
    login->setCheckable(true);
    connect(login, &QAction::triggered, this, &TrayApp::setStartAtLogin);
    // Read when the menu opens: the entry can also be changed in the system's settings.
    connect(&m_menu, &QMenu::aboutToShow, login, [login] { login->setChecked(autostart::isEnabled()); });
    m_menu.addSeparator();
    m_menu.addAction("Quit", qApp, &QCoreApplication::quit);
}

void TrayApp::openSettings()
{
    if (!m_window) {
        m_window = new SettingsWindow(m_settings, autostart::isEnabled());
        m_window->setAttribute(Qt::WA_DeleteOnClose);
        connect(m_window, &SettingsWindow::previewRequested, this,
                [this](const Settings &settings) { m_overlay.flash(settings); });
        connect(m_window, &SettingsWindow::saved, this, [this](const Settings &settings) {
            m_settings = settings;
            if (!saveSettings(m_settings, m_settingsPath))
                QMessageBox::warning(m_window, QString(),
                                     "The settings could not be saved to\n" + m_settingsPath);
            if (m_window->startAtLogin() != autostart::isEnabled())
                setStartAtLogin(m_window->startAtLogin());
            restart();
        });
    }
    m_window->show();
    m_window->raise();
    m_window->activateWindow();
}

void TrayApp::setActive(bool active)
{
    m_active = active;
    restart();
}

void TrayApp::setStartAtLogin(bool enabled)
{
    if (!autostart::setEnabled(enabled))
        QMessageBox::warning(nullptr, QString(), "The start at login could not be changed.");
}

void TrayApp::restart()
{
    if (m_active)
        m_timer.start(qRound(m_settings.intervalMinutes * 60'000));
    else
        m_timer.stop();
    m_activeAction->setChecked(m_active);
    m_tray.setIcon(m_active ? m_iconOn : m_iconOff);
    showTime();
}

void TrayApp::showTime()
{
    m_tray.setToolTip(m_active
        ? "Posture Reminder: next at " + QTime::currentTime().addMSecs(m_timer.interval()).toString("HH:mm")
        : QString("Posture Reminder: off"));
}

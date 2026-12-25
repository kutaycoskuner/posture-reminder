// ----------------------------------------------------------------------------------------
//   author          : Kutay Coskuner
//   ai-contributors : Claude Opus 5.6 (claude-opus-5-6)
//   last update     : 2026-12-25
//   disclaimer      : Provided as is, without warranty of any kind; use at your own risk.
//                     Check outputs before relying on them.
// ----------------------------------------------------------------------------------------
// tray_app.h -- the running app: tray icon and menu, the reminder timer, the settings window.

#pragma once

#include "core/settings.h"
#include "ui/overlay.h"

#include <QIcon>
#include <QMenu>
#include <QPointer>
#include <QSystemTrayIcon>
#include <QTimer>

class QAction;
class SettingsWindow;

class TrayApp : public QObject
{
    Q_OBJECT

public:
    /// Reads `settingsPath` and starts. Without that file (first start) the settings open.
    explicit TrayApp(const QString &settingsPath);

private:
    void buildMenu();
    void openSettings();
    void setActive(bool active);
    void setStartAtLogin(bool enabled);
    /// Starts or stops the timer to match m_active and the settings, and updates the tray.
    void restart();
    void showTime();

    QString m_settingsPath;
    Settings m_settings;
    bool m_active;  ///< for this run only; settings.autoStart decides how the next one begins
    Overlay m_overlay;
    QTimer m_timer;
    QIcon m_iconOn;
    QIcon m_iconOff;
    QMenu m_menu;
    QAction *m_activeAction = nullptr;
    QSystemTrayIcon m_tray;
    QPointer<SettingsWindow> m_window;  ///< exists only while open, to keep memory low
};

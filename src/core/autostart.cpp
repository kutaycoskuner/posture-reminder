// ----------------------------------------------------------------------------------------
//   author          : Kutay Coskuner
//   ai-contributors : Claude Opus 5.6 (claude-opus-5-6)
//   last update     : 2026-12-25
//   disclaimer      : Provided as is, without warranty of any kind; use at your own risk.
//                     Check outputs before relying on them.
// ----------------------------------------------------------------------------------------
// autostart.cpp -- see autostart.h.

#include "core/autostart.h"

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QSaveFile>
#include <QSettings>
#include <QStandardPaths>

#ifdef Q_OS_WIN

namespace {
const char *const kRunKey = "HKEY_CURRENT_USER\\Software\\Microsoft\\Windows\\CurrentVersion\\Run";
const char *const kValueName = "Posture Reminder";

QString command()
{
    return '"' + QDir::toNativeSeparators(QCoreApplication::applicationFilePath()) + '"';
}
}  // namespace

bool autostart::isEnabled()
{
    return QSettings(kRunKey, QSettings::NativeFormat).value(kValueName).toString() == command();
}

bool autostart::setEnabled(bool enabled)
{
    QSettings run(kRunKey, QSettings::NativeFormat);
    if (enabled)
        run.setValue(kValueName, command());
    else
        run.remove(kValueName);
    run.sync();
    return run.status() == QSettings::NoError;
}

#else

namespace {
/// The program to start: inside an AppImage the running file is a temporary mount, so the
/// AppImage itself.
QString program()
{
    const QString appImage = qEnvironmentVariable("APPIMAGE");
    return appImage.isEmpty() ? QCoreApplication::applicationFilePath() : appImage;
}

#ifdef Q_OS_MACOS
QString entryPath()
{
    return QDir::homePath() + "/Library/LaunchAgents/io.github.kutaycoskuner.posture-reminder.plist";
}

QByteArray entryText()
{
    return QString(R"(<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0">
<dict>
    <key>Label</key><string>io.github.kutaycoskuner.posture-reminder</string>
    <key>ProgramArguments</key><array><string>%1</string></array>
    <key>RunAtLoad</key><true/>
</dict>
</plist>
)").arg(program().toHtmlEscaped()).toUtf8();
}
#else
QString entryPath()
{
    return QStandardPaths::writableLocation(QStandardPaths::GenericConfigLocation)
           + "/autostart/posture-reminder.desktop";
}

QByteArray entryText()
{
    // Exec has two layers of escaping: its own quoting, then the .desktop string rules.
    QString exec = program();
    for (const char *special : {"\\", "\"", "`", "$"})
        exec.replace(special, QString("\\") + special);
    exec.replace("\\", "\\\\").replace("%", "%%");
    return ("[Desktop Entry]\nType=Application\nName=Posture Reminder\nExec=\"" + exec
            + "\"\nTerminal=false\n").toUtf8();
}
#endif
}  // namespace

bool autostart::isEnabled()
{
    QFile file(entryPath());
    return file.open(QIODevice::ReadOnly) && file.readAll() == entryText();
}

bool autostart::setEnabled(bool enabled)
{
    const QString path = entryPath();
    if (!enabled)
        return !QFile::exists(path) || QFile::remove(path);
    QDir().mkpath(QFileInfo(path).path());
    QSaveFile file(path);
    return file.open(QIODevice::WriteOnly) && file.write(entryText()) >= 0 && file.commit();
}

#endif

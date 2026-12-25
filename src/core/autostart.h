// ----------------------------------------------------------------------------------------
//   author          : Kutay Coskuner
//   ai-contributors : Claude Opus 5.6 (claude-opus-5-6)
//   last update     : 2026-12-25
//   disclaimer      : Provided as is, without warranty of any kind; use at your own risk.
//                     Check outputs before relying on them.
// ----------------------------------------------------------------------------------------
// autostart.h -- starts the app at login, for the current user only. The system's own entry
// is the single record of it (nothing in settings.ini), so the tray's tick can't disagree:
//   Windows  value in HKCU\Software\Microsoft\Windows\CurrentVersion\Run
//   macOS    ~/Library/LaunchAgents/io.github.kutaycoskuner.posture-reminder.plist
//   Linux    ~/.config/autostart/posture-reminder.desktop

#pragma once

namespace autostart {
/// True when the entry exists and starts this very program (not a copy that has moved).
bool isEnabled();

/// Creates or removes the entry. False when the system refused.
bool setEnabled(bool enabled);
}  // namespace autostart

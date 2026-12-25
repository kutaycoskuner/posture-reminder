// ----------------------------------------------------------------------------------------
//   author          : Kutay Coskuner
//   ai-contributors : Claude Opus 5.6 (claude-opus-5-6)
//   last update     : 2026-12-25
//   disclaimer      : Provided as is, without warranty of any kind; use at your own risk.
//                     Check outputs before relying on them.
// ----------------------------------------------------------------------------------------
// overlay.h -- the reminder itself: outlined text on top of everything, on one or all screens.
//
// The windows never take the keyboard focus and clicks go through them, so whatever the user
// is doing isn't interrupted. They exist only while the text is visible: nothing is kept in
// memory between reminders, and screens plugged in or out need no extra handling.

#pragma once

#include "core/settings.h"

#include <QTimer>
#include <QWidget>

#include <memory>
#include <vector>

class Overlay
{
public:
    Overlay();

    /// Shows the text for settings.durationSeconds; replaces one that is still visible.
    void flash(const Settings &settings);

private:
    std::vector<std::unique_ptr<QWidget>> m_windows;
    QTimer m_hideTimer;
};

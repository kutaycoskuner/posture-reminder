// ----------------------------------------------------------------------------------------
//   author          : Kutay Coskuner
//   ai-contributors : Claude Opus 5.6 (claude-opus-5-6)
//   last update     : 2026-12-25
//   disclaimer      : Provided as is, without warranty of any kind; use at your own risk.
//                     Check outputs before relying on them.
// ----------------------------------------------------------------------------------------
// settings.h -- the reminder's settings and their file (settings.ini in the user's config
// folder). The defaults below are the only place they are defined.

#pragma once

#include "core/placement.h"

#include <QColor>
#include <QString>

struct Settings
{
    // Allowed ranges: used by normalized() and by the fields of the settings window.
    static constexpr double kMinInterval = 0.1, kMaxInterval = 24 * 60;  // minutes
    static constexpr double kMinDuration = 0.2, kMaxDuration = 60;       // seconds
    static constexpr int kMaxOffset = 10000;
    static constexpr int kMinFontSize = 6, kMaxFontSize = 400;
    static constexpr int kMaxOutline = 20;

    bool autoStart = true;  ///< reminders run once the app opens; off = tray > Active starts them
    QString message = "Dik dur!";
    double intervalMinutes = 8;
    double durationSeconds = 1;

    Anchor anchor = Anchor::Bottom;
    int offsetX = 0;    ///< pixels, positive = right
    int offsetY = 160;  ///< pixels, positive = up
    bool allScreens = true;

    QString fontFamily = "Linux Libertine G";  ///< Qt picks another font when it's missing
    int fontSize = 72;                         ///< points
    bool bold = true;
    bool italic = false;
    QColor textColor = QColor(0xff, 0xff, 0xff);
    int outlineWidth = 2;  ///< pixels around each letter, 0 = none
    QColor outlineColor = QColor(0, 0, 0);

    bool operator==(const Settings &) const = default;

    /// A copy with every value inside its range and the duration shorter than the interval.
    Settings normalized() const;
};

/// Reads `path`; missing or invalid values get their defaults.
Settings loadSettings(const QString &path);

/// Writes `path`. False when it can't be written.
bool saveSettings(const Settings &settings, const QString &path);

// ----------------------------------------------------------------------------------------
//   author          : Kutay Coskuner
//   ai-contributors : Claude Opus 5.6 (claude-opus-5-6)
//   last update     : 2026-12-25
//   disclaimer      : Provided as is, without warranty of any kind; use at your own risk.
//                     Check outputs before relying on them.
// ----------------------------------------------------------------------------------------
// settings.cpp -- see settings.h.

#include "core/settings.h"

#include <QSettings>

#include <algorithm>
#include <cmath>

namespace {
double number(const QSettings &file, const char *key, double fallback)
{
    bool ok = false;
    const double value = file.value(key, fallback).toDouble(&ok);
    return ok && std::isfinite(value) ? value : fallback;
}

int whole(const QSettings &file, const char *key, int fallback)
{
    bool ok = false;
    const int value = file.value(key, fallback).toInt(&ok);
    return ok ? value : fallback;
}

QColor color(const QSettings &file, const char *key, const QColor &fallback)
{
    const QColor value(file.value(key).toString());
    return value.isValid() ? value : fallback;
}
}  // namespace

Settings Settings::normalized() const
{
    Settings s = *this;
    s.intervalMinutes = std::clamp(s.intervalMinutes, kMinInterval, kMaxInterval);
    // At most half the interval, so there is always a pause between two reminders.
    s.durationSeconds = std::clamp(s.durationSeconds, kMinDuration,
                                   std::min(kMaxDuration, s.intervalMinutes * 60 / 2));
    s.offsetX = std::clamp(s.offsetX, -kMaxOffset, kMaxOffset);
    s.offsetY = std::clamp(s.offsetY, -kMaxOffset, kMaxOffset);
    s.fontSize = std::clamp(s.fontSize, kMinFontSize, kMaxFontSize);
    s.outlineWidth = std::clamp(s.outlineWidth, 0, kMaxOutline);
    return s;
}

Settings loadSettings(const QString &path)
{
    const QSettings file(path, QSettings::IniFormat);
    const Settings defaults;
    Settings s;
    s.autoStart = file.value("auto_start", defaults.autoStart).toBool();
    // An unquoted comma in a hand-edited file makes QSettings return a list.
    s.message = file.value("message", defaults.message).toStringList().join(", ");
    s.intervalMinutes = number(file, "interval_minutes", defaults.intervalMinutes);
    s.durationSeconds = number(file, "duration_seconds", defaults.durationSeconds);
    s.anchor = anchorFromName(file.value("anchor").toString(), defaults.anchor);
    s.offsetX = whole(file, "offset_x", defaults.offsetX);
    s.offsetY = whole(file, "offset_y", defaults.offsetY);
    s.allScreens = file.value("all_screens", defaults.allScreens).toBool();
    s.fontFamily = file.value("font_family", defaults.fontFamily).toString();
    s.fontSize = whole(file, "font_size", defaults.fontSize);
    s.bold = file.value("font_bold", defaults.bold).toBool();
    s.italic = file.value("font_italic", defaults.italic).toBool();
    s.textColor = color(file, "text_color", defaults.textColor);
    s.outlineWidth = whole(file, "outline_width", defaults.outlineWidth);
    s.outlineColor = color(file, "outline_color", defaults.outlineColor);
    return s.normalized();
}

bool saveSettings(const Settings &settings, const QString &path)
{
    const Settings s = settings.normalized();
    QSettings file(path, QSettings::IniFormat);
    file.setValue("auto_start", s.autoStart);
    file.setValue("message", s.message);
    file.setValue("interval_minutes", s.intervalMinutes);
    file.setValue("duration_seconds", s.durationSeconds);
    file.setValue("anchor", anchorName(s.anchor));
    file.setValue("offset_x", s.offsetX);
    file.setValue("offset_y", s.offsetY);
    file.setValue("all_screens", s.allScreens);
    file.setValue("font_family", s.fontFamily);
    file.setValue("font_size", s.fontSize);
    file.setValue("font_bold", s.bold);
    file.setValue("font_italic", s.italic);
    file.setValue("text_color", s.textColor.name());
    file.setValue("outline_width", s.outlineWidth);
    file.setValue("outline_color", s.outlineColor.name());
    file.sync();
    return file.status() == QSettings::NoError;
}

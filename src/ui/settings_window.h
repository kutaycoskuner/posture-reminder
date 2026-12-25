// ----------------------------------------------------------------------------------------
//   author          : Kutay Coskuner
//   ai-contributors : Claude Opus 5.6 (claude-opus-5-6)
//   last update     : 2026-12-25
//   disclaimer      : Provided as is, without warranty of any kind; use at your own risk.
//                     Check outputs before relying on them.
// ----------------------------------------------------------------------------------------
// settings_window.h -- the form for all settings, opened from the tray.

#pragma once

#include "core/settings.h"

#include <QDialog>

class QCheckBox;
class QComboBox;
class QDoubleSpinBox;
class QFontComboBox;
class QPlainTextEdit;
class QSpinBox;

/// Edits a copy of the settings. Save emits saved() and closes; Preview emits
/// previewRequested() with the unsaved values.
class SettingsWindow : public QDialog
{
    Q_OBJECT

public:
    /// `startAtLogin` isn't part of Settings: the system keeps it (see core/autostart.h).
    SettingsWindow(const Settings &settings, bool startAtLogin, QWidget *parent = nullptr);

    /// The values in the form.
    Settings settings() const;
    bool startAtLogin() const;

signals:
    void saved(const Settings &settings);
    void previewRequested(const Settings &settings);

private:
    QColor m_textColor;
    QColor m_outlineColor;
    QPlainTextEdit *m_message;
    QDoubleSpinBox *m_interval;
    QDoubleSpinBox *m_duration;
    QComboBox *m_anchor;
    QSpinBox *m_offsetX;
    QSpinBox *m_offsetY;
    QCheckBox *m_allScreens;
    QFontComboBox *m_font;
    QSpinBox *m_fontSize;
    QCheckBox *m_bold;
    QCheckBox *m_italic;
    QSpinBox *m_outlineWidth;
    QCheckBox *m_startAtLogin;
    QCheckBox *m_autoStart;
};

// ----------------------------------------------------------------------------------------
//   author          : Kutay Coskuner
//   ai-contributors : Claude Opus 5.6 (claude-opus-5-6)
//   last update     : 2026-12-25
//   disclaimer      : Provided as is, without warranty of any kind; use at your own risk.
//                     Check outputs before relying on them.
// ----------------------------------------------------------------------------------------
// settings_window.cpp -- see settings_window.h.

#include "ui/settings_window.h"

#include <QCheckBox>
#include <QColorDialog>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QFontComboBox>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QSpinBox>

namespace {
// Flat fields and buttons; the colours come from the palette set in main.cpp.
const char *const kStyle = R"(
    QLabel { color: palette(placeholder-text); }
    QPlainTextEdit, QAbstractSpinBox, QComboBox, QPushButton {
        background: palette(base);
        border: 1px solid palette(mid);
        border-radius: 3px;
        padding: 4px 8px;
    }
    QPlainTextEdit:focus, QAbstractSpinBox:focus, QComboBox:focus, QPushButton:focus {
        border-color: palette(highlight);
    }
    QPushButton:hover, QComboBox:hover { background: palette(button); }
    QPushButton:default { border-color: palette(highlight); }
    QComboBox::drop-down { border: none; width: 16px; }
)";

/// Mouse wheel, arrow keys and typing change a number, so no arrow buttons.
template <typename Field, typename Value>
Field *numberField(Value value, Value min, Value max, const QString &prefix, const QString &suffix)
{
    auto *field = new Field;
    field->setButtonSymbols(QAbstractSpinBox::NoButtons);
    field->setRange(min, max);
    field->setPrefix(prefix);
    field->setSuffix(suffix);
    field->setValue(value);
    return field;
}

/// A button showing `color`; a click opens the colour picker and changes it.
QPushButton *colorButton(QColor &color, const QString &title)
{
    auto *button = new QPushButton;
    button->setAutoDefault(false);
    const auto refresh = [button, &color] {
        QPixmap swatch(16, 16);
        swatch.fill(color);
        button->setIcon(swatch);
        button->setText(color.name());
    };
    refresh();
    QObject::connect(button, &QPushButton::clicked, button, [button, &color, title, refresh] {
        const QColor picked = QColorDialog::getColor(color, button->window(), title);
        if (picked.isValid()) {
            color = picked;
            refresh();
        }
    });
    return button;
}

QHBoxLayout *row(std::initializer_list<QWidget *> widgets)
{
    auto *layout = new QHBoxLayout;
    layout->setSpacing(8);
    for (QWidget *widget : widgets)
        layout->addWidget(widget);
    layout->addStretch();
    return layout;
}
}  // namespace

SettingsWindow::SettingsWindow(const Settings &settings, bool startAtLogin, QWidget *parent)
    : QDialog(parent)
    , m_textColor(settings.textColor)
    , m_outlineColor(settings.outlineColor)
{
    using S = Settings;
    setWindowTitle("Settings");
    setStyleSheet(kStyle);

    m_message = new QPlainTextEdit(settings.message);
    m_message->setTabChangesFocus(true);
    m_message->setFixedHeight(m_message->fontMetrics().lineSpacing() * 2 + 24);

    m_interval = numberField<QDoubleSpinBox>(settings.intervalMinutes, S::kMinInterval, S::kMaxInterval, "", " min");
    m_interval->setDecimals(1);
    m_duration = numberField<QDoubleSpinBox>(settings.durationSeconds, S::kMinDuration, S::kMaxDuration, "", " s");
    m_duration->setDecimals(1);

    m_anchor = new QComboBox;
    for (const char *name : kAnchorNames)
        m_anchor->addItem(name);
    m_anchor->setCurrentIndex(static_cast<int>(settings.anchor));
    m_offsetX = numberField<QSpinBox>(settings.offsetX, -S::kMaxOffset, S::kMaxOffset, "right ", " px");
    m_offsetX->setToolTip("Distance from the position; negative = left");
    m_offsetY = numberField<QSpinBox>(settings.offsetY, -S::kMaxOffset, S::kMaxOffset, "up ", " px");
    m_offsetY->setToolTip("Distance from the position; negative = down");
    m_allScreens = new QCheckBox("every screen");
    m_allScreens->setChecked(settings.allScreens);

    m_font = new QFontComboBox;
    m_font->setCurrentFont(QFont(settings.fontFamily));
    // The box shows the replacement of a missing font; keep the saved name until changed.
    m_font->setEditText(settings.fontFamily);
    m_fontSize = numberField<QSpinBox>(settings.fontSize, S::kMinFontSize, S::kMaxFontSize, "", " pt");
    m_bold = new QCheckBox("bold");
    m_bold->setChecked(settings.bold);
    m_italic = new QCheckBox("italic");
    m_italic->setChecked(settings.italic);
    m_outlineWidth = numberField<QSpinBox>(settings.outlineWidth, 0, S::kMaxOutline, "", " px");
    m_outlineWidth->setSpecialValueText("none");

    m_startAtLogin = new QCheckBox("start at login");
    m_startAtLogin->setChecked(startAtLogin);
    m_autoStart = new QCheckBox("start reminders automatically");
    m_autoStart->setChecked(settings.autoStart);
    m_autoStart->setToolTip("Off: the app opens with reminders off; Active in the tray menu starts them");

    auto *preview = new QPushButton("Preview");
    preview->setAutoDefault(false);
    connect(preview, &QPushButton::clicked, this, [this] { emit previewRequested(this->settings()); });
    auto *save = new QPushButton("Save");
    save->setDefault(true);
    connect(save, &QPushButton::clicked, this, [this] {
        emit saved(this->settings());
        accept();
    });
    auto *buttons = new QHBoxLayout;
    buttons->setSpacing(8);
    buttons->addStretch();
    buttons->addWidget(preview);
    buttons->addWidget(save);

    auto *form = new QFormLayout(this);
    form->setContentsMargins(20, 20, 20, 20);
    form->setHorizontalSpacing(20);
    form->setVerticalSpacing(10);
    form->setLabelAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    form->addRow("text", m_message);
    form->addRow("every", row({m_interval, new QLabel("for"), m_duration}));
    form->addRow("position", row({m_anchor, m_offsetX, m_offsetY}));
    form->addRow(QString(), m_allScreens);
    form->addRow("font", m_font);
    form->addRow(QString(), row({m_fontSize, m_bold, m_italic}));
    form->addRow("color", row({colorButton(m_textColor, "Text color")}));
    form->addRow("outline", row({m_outlineWidth, colorButton(m_outlineColor, "Outline color")}));
    form->addRow("startup", m_startAtLogin);
    form->addRow(QString(), m_autoStart);
    form->addRow(buttons);
}

Settings SettingsWindow::settings() const
{
    Settings s;
    s.autoStart = m_autoStart->isChecked();
    s.message = m_message->toPlainText();
    s.intervalMinutes = m_interval->value();
    s.durationSeconds = m_duration->value();
    s.anchor = static_cast<Anchor>(m_anchor->currentIndex());
    s.offsetX = m_offsetX->value();
    s.offsetY = m_offsetY->value();
    s.allScreens = m_allScreens->isChecked();
    s.fontFamily = m_font->currentText();
    s.fontSize = m_fontSize->value();
    s.bold = m_bold->isChecked();
    s.italic = m_italic->isChecked();
    s.textColor = m_textColor;
    s.outlineWidth = m_outlineWidth->value();
    s.outlineColor = m_outlineColor;
    return s.normalized();
}

bool SettingsWindow::startAtLogin() const
{
    return m_startAtLogin->isChecked();
}

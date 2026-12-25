// ----------------------------------------------------------------------------------------
//   author          : Kutay Coskuner
//   ai-contributors : Claude Opus 5.6 (claude-opus-5-6)
//   last update     : 2026-12-25
//   disclaimer      : Provided as is, without warranty of any kind; use at your own risk.
//                     Check outputs before relying on them.
// ----------------------------------------------------------------------------------------
// overlay.cpp -- see overlay.h.

#include "ui/overlay.h"

#include <QFontMetricsF>
#include <QGuiApplication>
#include <QPainter>
#include <QPainterPath>
#include <QScreen>

namespace {
/// The text as a shape, so the outline is one stroke around it.
QPainterPath textShape(const Settings &s, const QScreen &screen)
{
    QFont font(s.fontFamily);
    // Points to pixels by hand: a path has no paint device that would do it.
    font.setPixelSize(qMax(1, qRound(s.fontSize * screen.logicalDotsPerInch() / 72)));
    font.setBold(s.bold);
    font.setItalic(s.italic);

    const QFontMetricsF metrics(font);
    QPainterPath path;
    path.setFillRule(Qt::WindingFill);  // overlapping letters stay filled
    double y = 0;
    for (const QString &line : s.message.split('\n')) {
        path.addText(-metrics.horizontalAdvance(line) / 2, y, font, line);
        y += metrics.lineSpacing();
    }
    return path;
}

/// One screen's see-through window, as large as the text and no larger.
class TextWindow : public QWidget
{
public:
    TextWindow(const Settings &s, QScreen *screen)
        : QWidget(nullptr, Qt::Tool | Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint
                               | Qt::WindowTransparentForInput | Qt::WindowDoesNotAcceptFocus
                               | Qt::NoDropShadowWindowHint)
        , m_path(textShape(s, *screen))
        , m_textColor(s.textColor)
        , m_outline(s.outlineColor, 2.0 * s.outlineWidth, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin)
    {
        setAttribute(Qt::WA_TranslucentBackground);
        setAttribute(Qt::WA_ShowWithoutActivating);
        setAttribute(Qt::WA_MacAlwaysShowToolWindow);  // else hidden while another app is active

        const double margin = s.outlineWidth + 1;  // 1 px for the smoothed edge
        const QRect box = m_path.boundingRect().adjusted(-margin, -margin, margin, margin).toAlignedRect();
        m_path.translate(-box.topLeft());
        setScreen(screen);
        setGeometry(QRect(originFor(s.anchor, {s.offsetX, s.offsetY}, box.size(), screen->geometry()),
                          box.size()));
    }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);
        // Half of the stroke lies inside the letters; the fill on top covers it.
        if (m_outline.widthF() > 0)
            painter.strokePath(m_path, m_outline);
        painter.fillPath(m_path, m_textColor);
    }

private:
    QPainterPath m_path;
    QColor m_textColor;
    QPen m_outline;
};
}  // namespace

Overlay::Overlay()
{
    m_hideTimer.setSingleShot(true);
    m_hideTimer.callOnTimeout([this] { m_windows.clear(); });
}

void Overlay::flash(const Settings &settings)
{
    m_windows.clear();
    if (settings.message.trimmed().isEmpty())
        return;
    const QList<QScreen *> screens = settings.allScreens
        ? QGuiApplication::screens() : QList<QScreen *>{QGuiApplication::primaryScreen()};
    for (QScreen *screen : screens) {
        if (!screen)  // no primary screen while every monitor is off
            continue;
        m_windows.push_back(std::make_unique<TextWindow>(settings, screen));
        m_windows.back()->show();
    }
    m_hideTimer.start(qRound(settings.durationSeconds * 1000));
}

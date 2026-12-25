// ----------------------------------------------------------------------------------------
//   author          : Kutay Coskuner
//   ai-contributors : Claude Opus 5.6 (claude-opus-5-6)
//   last update     : 2026-12-25
//   disclaimer      : Provided as is, without warranty of any kind; use at your own risk.
//                     Check outputs before relying on them.
// ----------------------------------------------------------------------------------------
// placement.h -- where the reminder goes on a screen: an anchor point plus an offset.

#pragma once

#include <QPoint>
#include <QRect>
#include <QSize>
#include <QString>

#include <array>

/// Row by row, so value / 3 is the row and value % 3 the column (see originFor).
enum class Anchor { TopLeft, Top, TopRight, Left, Center, Right, BottomLeft, Bottom, BottomRight };

/// Names used in settings.ini and the settings window, in the order of Anchor.
inline constexpr std::array<const char *, 9> kAnchorNames{
    "top-left", "top", "top-right", "left", "center", "right", "bottom-left", "bottom", "bottom-right"};

QString anchorName(Anchor anchor);

/// The anchor called `name`, or `fallback` for an unknown name.
Anchor anchorFromName(const QString &name, Anchor fallback);

/// Top-left corner for a box of `size` whose anchor point sits on the same point of `screen`,
/// then moved by `offset`: positive x = right, positive y = up, for every anchor.
QPoint originFor(Anchor anchor, QPoint offset, QSize size, const QRect &screen);

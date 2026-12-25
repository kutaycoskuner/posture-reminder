// ----------------------------------------------------------------------------------------
//   author          : Kutay Coskuner
//   ai-contributors : Claude Opus 5.6 (claude-opus-5-6)
//   last update     : 2026-12-25
//   disclaimer      : Provided as is, without warranty of any kind; use at your own risk.
//                     Check outputs before relying on them.
// ----------------------------------------------------------------------------------------
// placement.cpp -- see placement.h.

#include "core/placement.h"

QString anchorName(Anchor anchor)
{
    return QString::fromLatin1(kAnchorNames.at(static_cast<std::size_t>(anchor)));
}

Anchor anchorFromName(const QString &name, Anchor fallback)
{
    for (std::size_t i = 0; i < kAnchorNames.size(); ++i) {
        if (name == QLatin1String(kAnchorNames[i]))
            return static_cast<Anchor>(i);
    }
    return fallback;
}

QPoint originFor(Anchor anchor, QPoint offset, QSize size, const QRect &screen)
{
    const int column = static_cast<int>(anchor) % 3;
    const int row = static_cast<int>(anchor) / 3;
    // column 0, 1, 2 = none, half, all of the free space to the left; rows likewise
    return {screen.x() + (screen.width() - size.width()) * column / 2 + offset.x(),
            screen.y() + (screen.height() - size.height()) * row / 2 - offset.y()};
}

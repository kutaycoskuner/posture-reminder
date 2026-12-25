// ----------------------------------------------------------------------------------------
//   author          : Kutay Coskuner
//   ai-contributors : Claude Opus 5.6 (claude-opus-5-6)
//   last update     : 2026-12-25
//   disclaimer      : Provided as is, without warranty of any kind; use at your own risk.
//                     Check outputs before relying on them.
// ----------------------------------------------------------------------------------------
// test_placement.cpp -- tests of core/placement.h.

#include "core/placement.h"

#include <QTest>

class TestPlacement : public QObject
{
    Q_OBJECT

private slots:
    void putsTheBoxOnItsAnchor_data();
    void putsTheBoxOnItsAnchor();
    void offsetMovesRightAndUp();
    void followsTheScreensPosition();
    void namesRoundTrip();
    void unknownNameGivesTheFallback();

private:
    const QRect m_screen{0, 0, 1000, 800};
    const QSize m_box{200, 100};
};

void TestPlacement::putsTheBoxOnItsAnchor_data()
{
    QTest::addColumn<Anchor>("anchor");
    QTest::addColumn<QPoint>("expected");
    QTest::newRow("top-left") << Anchor::TopLeft << QPoint(0, 0);
    QTest::newRow("top") << Anchor::Top << QPoint(400, 0);
    QTest::newRow("top-right") << Anchor::TopRight << QPoint(800, 0);
    QTest::newRow("left") << Anchor::Left << QPoint(0, 350);
    QTest::newRow("center") << Anchor::Center << QPoint(400, 350);
    QTest::newRow("right") << Anchor::Right << QPoint(800, 350);
    QTest::newRow("bottom-left") << Anchor::BottomLeft << QPoint(0, 700);
    QTest::newRow("bottom") << Anchor::Bottom << QPoint(400, 700);
    QTest::newRow("bottom-right") << Anchor::BottomRight << QPoint(800, 700);
}

void TestPlacement::putsTheBoxOnItsAnchor()
{
    QFETCH(Anchor, anchor);
    QFETCH(QPoint, expected);
    QCOMPARE(originFor(anchor, {0, 0}, m_box, m_screen), expected);
}

void TestPlacement::offsetMovesRightAndUp()
{
    QCOMPARE(originFor(Anchor::Bottom, {40, 160}, m_box, m_screen), QPoint(440, 540));
    QCOMPARE(originFor(Anchor::TopRight, {-40, -40}, m_box, m_screen), QPoint(760, 40));
}

void TestPlacement::followsTheScreensPosition()
{
    // A second monitor to the left of and higher than the primary one.
    const QRect left(-1000, -200, 1000, 800);
    QCOMPARE(originFor(Anchor::Center, {0, 0}, m_box, left), QPoint(-600, 150));
}

void TestPlacement::namesRoundTrip()
{
    for (std::size_t i = 0; i < kAnchorNames.size(); ++i) {
        const auto anchor = static_cast<Anchor>(i);
        QCOMPARE(anchorFromName(anchorName(anchor), Anchor::Center), anchor);
    }
}

void TestPlacement::unknownNameGivesTheFallback()
{
    QCOMPARE(anchorFromName("middle", Anchor::Bottom), Anchor::Bottom);
}

QTEST_APPLESS_MAIN(TestPlacement)
#include "test_placement.moc"

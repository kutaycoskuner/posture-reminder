// ----------------------------------------------------------------------------------------
//   author          : Kutay Coskuner
//   ai-contributors : Claude Opus 5.6 (claude-opus-5-6)
//   last update     : 2026-12-25
//   disclaimer      : Provided as is, without warranty of any kind; use at your own risk.
//                     Check outputs before relying on them.
// ----------------------------------------------------------------------------------------
// test_settings.cpp -- tests of core/settings.h; files go into a temporary folder.

#include "core/settings.h"

#include <QFile>
#include <QTemporaryDir>
#include <QTest>

class TestSettings : public QObject
{
    Q_OBJECT

private slots:
    void missingFileGivesDefaults();
    void roundTrips();
    void invalidValuesGetDefaults();
    void outOfRangeValuesAreClamped();
    void durationStaysShorterThanTheInterval();
    void unquotedCommaKeepsTheText();

private:
    /// Writes a hand-edited settings file; a new name each time, since QSettings caches files.
    QString write(const QByteArray &text)
    {
        const QString path = m_folder.filePath(QString("edited-%1.ini").arg(++m_files));
        QFile file(path);
        if (!file.open(QIODevice::WriteOnly) || file.write(text) != text.size())
            qFatal("can't write the test file");
        return path;
    }

    QTemporaryDir m_folder;
    int m_files = 0;
};

void TestSettings::missingFileGivesDefaults()
{
    QVERIFY(loadSettings(m_folder.filePath("none.ini")) == Settings());
}

void TestSettings::roundTrips()
{
    Settings s;
    s.autoStart = false;
    s.message = QString::fromUtf8("Sırtını düzelt, \"dik\" dur; 100%\nStand up!");
    s.intervalMinutes = 12.5;
    s.durationSeconds = 2.5;
    s.anchor = Anchor::TopRight;
    s.offsetX = -40;
    s.offsetY = -60;
    s.allScreens = false;
    s.fontFamily = "Arial";
    s.fontSize = 48;
    s.bold = false;
    s.italic = true;
    s.textColor = QColor("#ff8800");
    s.outlineWidth = 0;
    s.outlineColor = QColor("#112233");
    const QString path = m_folder.filePath("saved.ini");
    QVERIFY(saveSettings(s, path));
    QVERIFY(loadSettings(path) == s);
}

void TestSettings::invalidValuesGetDefaults()
{
    const Settings s = loadSettings(write(
        "[General]\ninterval_minutes=often\nduration_seconds=nan\nanchor=middle\n"
        "font_size=big\ntext_color=nocolor\n"));
    QVERIFY(s == Settings());
}

void TestSettings::outOfRangeValuesAreClamped()
{
    const Settings s = loadSettings(write(
        "[General]\ninterval_minutes=-5\nfont_size=99999\noutline_width=-1\n"));
    QCOMPARE(s.intervalMinutes, double(Settings::kMinInterval));
    QCOMPARE(s.fontSize, int(Settings::kMaxFontSize));
    QCOMPARE(s.outlineWidth, 0);
}

void TestSettings::durationStaysShorterThanTheInterval()
{
    Settings s;
    s.intervalMinutes = 0.1;  // 6 s
    s.durationSeconds = 60;
    QCOMPARE(s.normalized().durationSeconds, 3.0);
}

void TestSettings::unquotedCommaKeepsTheText()
{
    QCOMPARE(loadSettings(write("[General]\nmessage=Sit up, please\n")).message,
             QString("Sit up, please"));
}

QTEST_GUILESS_MAIN(TestSettings)
#include "test_settings.moc"

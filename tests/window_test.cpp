#include "mainwindow.h"
#include "sequences.h"

#include <QLineEdit>
#include <QLabel>
#include <QMap>
#include <QPushButton>
#include <QTest>

class WindowTest : public QObject
{
    Q_OBJECT

private slots:
    void keyboard()
    {
        MainWindow window;
        auto *display = window.findChild<QLineEdit *>("display");
        auto *hint = window.findChild<QLabel *>("hint");
        QVERIFY(display && hint);
        QTest::keyClicks(&window, "123+");
        QCOMPARE(hint->text(), QStringLiteral("123 +"));
        QTest::keyClick(&window, Qt::Key_7, Qt::KeypadModifier);
        QTest::keyClick(&window, Qt::Key_Enter, Qt::KeypadModifier);
        QCOMPARE(display->text(), QStringLiteral("130"));
        QVERIFY(hint->text().isEmpty());
        QTest::keyClick(&window, Qt::Key_Escape);
        QCOMPARE(display->text(), QStringLiteral("0"));
    }

    void buttons_data()
    {
        QTest::addColumn<QString>("keys");
        QTest::addColumn<QString>("expected");
        for (const auto &s : sequences)
            QTest::newRow(s.keys.c_str()) << QString::fromStdString(s.keys)
                                         << QString::fromStdString(s.expected);
    }

    void buttons()
    {
        QFETCH(QString, keys);
        QFETCH(QString, expected);
        MainWindow window;
        const QMap<QChar, QString> names = {
            {'+', "Add"}, {'-', "Sub"}, {'*', "Mul"}, {'/', "Div"},
            {'.', "Dot"}, {'=', "Eq"}, {'C', "Clear"}, {'<', "Back"},
            {'S', "Sign"}, {'E', "CE"}, {'%', "Percent"}
        };
        for (QChar key : keys) {
            const QString name = "btn" + names.value(key, QString(key));
            auto *button = window.findChild<QPushButton *>(name);
            QVERIFY2(button, qPrintable(name));
            button->click();
        }
        auto *display = window.findChild<QLineEdit *>("display");
        QVERIFY(display);
        QCOMPARE(display->text(), expected);
    }
};

QTEST_MAIN(WindowTest)
#include "window_test.moc"

#include <QtTest>
#include <QTemporaryFile>
#include <QTextStream>
#include <QFile>

#include "mainwindow.h"

class TestMainWindow : public QObject
{
    Q_OBJECT

private slots:
    void testInitialState();
    void testLoadXmlFile();
    void testLoadInvalidFile();
    void testSaveWithoutXml();
};

void TestMainWindow::testInitialState()
{
    MainWindow window;

    QVERIFY(window.isXmlLoaded() == false);
    QCOMPARE(window.getXmlData(), QString(""));
}

void TestMainWindow::testLoadXmlFile()
{
    QTemporaryFile file;

    QVERIFY(file.open());

    QTextStream out(&file);
    out << "<root><name>Narayan</name></root>";
    out.flush();

    MainWindow window;

    QVERIFY(window.loadXmlFile(file.fileName()));
    QVERIFY(window.isXmlLoaded());

    QCOMPARE(window.getXmlData(),
             QString("<root><name>Narayan</name></root>"));
}

void TestMainWindow::testLoadInvalidFile()
{
    MainWindow window;

    QVERIFY(window.loadXmlFile("invalid.xml") == false);
}

void TestMainWindow::testSaveWithoutXml()
{
    MainWindow window;

    QTemporaryFile file;

    QVERIFY(file.open());

    QVERIFY(window.saveXmlFile(file.fileName()) == false);
}

QTEST_MAIN(TestMainWindow)

#include "testfilee.moc"
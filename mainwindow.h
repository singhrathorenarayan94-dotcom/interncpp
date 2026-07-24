#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QFile>
#include <QFileDialog>
#include <QTextStream>
#include <QString>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

    // Functions for Unit Testing
    bool loadXmlFile(const QString &fileName);
    bool saveXmlFile(const QString &fileName);

    QString getXmlData() const;
    bool isXmlLoaded() const;

private slots:
    void on_readButton_clicked();
    void on_saveButton_clicked();

private:
    Ui::MainWindow *ui;
    QString xmlContent;
};

#endif // MAINWINDOW_H
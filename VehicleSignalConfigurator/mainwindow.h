#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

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

private slots:
    void on_assignButton_clicked();
    void on_deleteButton_clicked();
    void on_validateButton_clicked();
    void on_saveButton_clicked();
    void on_loadButton_clicked();
    void on_editButton_clicked();
    void on_assignmentTableWidget_cellClicked(int row, int column);

private:
    Ui::MainWindow *ui;

    void loadSignals();
    void loadComponents();
};

#endif // MAINWINDOW_H
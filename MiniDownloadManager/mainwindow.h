#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QFile>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

struct DownloadItem
{
    QString url;
    QString fileName;
    QString filePath;
    QNetworkReply *reply = nullptr;
    QFile *file = nullptr;
    int row = -1;
};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_addButton_clicked();
    void on_startButton_clicked();
    void on_removeButton_clicked();
    void on_clearButton_clicked();

    void downloadProgress(qint64 bytesReceived, qint64 bytesTotal);
    void downloadReadyRead();
    void downloadFinished();

private:
    Ui::MainWindow *ui;

    QNetworkAccessManager *manager;

    QList<DownloadItem*> downloads;

    void startDownload(DownloadItem *item);
    QString getFileName(const QUrl &url);
};

#endif // MAINWINDOW_H
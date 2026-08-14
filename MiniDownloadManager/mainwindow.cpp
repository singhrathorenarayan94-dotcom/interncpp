#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QFileDialog>
#include <QMessageBox>
#include <QDir>
#include <QFileInfo>
#include <QUrl>
#include <QStandardPaths>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    manager = new QNetworkAccessManager(this);

    // Table setup
    ui->downloadTableWidget->setColumnCount(4);

    QStringList headers;
    headers << "File Name" << "URL" << "Status" << "Progress";

    ui->downloadTableWidget->setHorizontalHeaderLabels(headers);

    ui->downloadTableWidget->setSelectionBehavior(
        QAbstractItemView::SelectRows);

    ui->downloadTableWidget->setEditTriggers(
        QAbstractItemView::NoEditTriggers);

    ui->downloadTableWidget->horizontalHeader()
        ->setStretchLastSection(true);
}

MainWindow::~MainWindow()
{
    for (DownloadItem *item : downloads)
    {
        if (item->reply)
            item->reply->abort();

        delete item->file;
        delete item;
    }

    delete ui;
}
void MainWindow::on_addButton_clicked()
{
    QString urlString = ui->urlLineEdit->text().trimmed();

    if (urlString.isEmpty())
    {
        QMessageBox::warning(
            this,
            "Error",
            "Please enter a download URL.");
        return;
    }

    QUrl url(urlString);

    if (!url.isValid() || url.scheme().isEmpty())
    {
        QMessageBox::warning(
            this,
            "Error",
            "Please enter a valid URL.");
        return;
    }

    QString fileName = getFileName(url);

    if (fileName.isEmpty())
        fileName = "downloaded_file";

    DownloadItem *item = new DownloadItem;

    item->url = urlString;
    item->fileName = fileName;

    int row = ui->downloadTableWidget->rowCount();

    ui->downloadTableWidget->insertRow(row);

    ui->downloadTableWidget->setItem(
        row, 0, new QTableWidgetItem(fileName));

    ui->downloadTableWidget->setItem(
        row, 1, new QTableWidgetItem(urlString));

    ui->downloadTableWidget->setItem(
        row, 2, new QTableWidgetItem("Waiting"));

    ui->downloadTableWidget->setItem(
        row, 3, new QTableWidgetItem("0%"));

    item->row = row;

    downloads.append(item);

    ui->urlLineEdit->clear();
}
void MainWindow::on_startButton_clicked()
{
    int row = ui->downloadTableWidget->currentRow();

    if (row < 0 || row >= downloads.size())
    {
        QMessageBox::warning(
            this,
            "Error",
            "Please select a download.");
        return;
    }

    DownloadItem *item = downloads[row];

    if (item->reply)
    {
        QMessageBox::information(
            this,
            "Download",
            "Download is already running.");
        return;
    }

    startDownload(item);
}
void MainWindow::startDownload(DownloadItem *item)
{
    QString defaultPath =
        QStandardPaths::writableLocation(
            QStandardPaths::DownloadLocation);

    QString filePath =
        QFileDialog::getSaveFileName(
            this,
            "Save File",
            defaultPath + "/" + item->fileName);

    if (filePath.isEmpty())
        return;

    item->filePath = filePath;

    item->file = new QFile(filePath);

    if (!item->file->open(QIODevice::WriteOnly))
    {
        QMessageBox::warning(
            this,
            "Error",
            "Could not create the file.");

        delete item->file;
        item->file = nullptr;

        return;
    }

    QNetworkRequest request(QUrl(item->url));

    item->reply = manager->get(request);

    ui->downloadTableWidget
        ->item(item->row, 2)
        ->setText("Downloading");

    connect(item->reply,
            &QNetworkReply::downloadProgress,
            this,
            &MainWindow::downloadProgress);

    connect(item->reply,
            &QNetworkReply::readyRead,
            this,
            &MainWindow::downloadReadyRead);

    connect(item->reply,
            &QNetworkReply::finished,
            this,
            &MainWindow::downloadFinished);
}
void MainWindow::downloadProgress(
    qint64 bytesReceived,
    qint64 bytesTotal)
{
    QNetworkReply *reply =
        qobject_cast<QNetworkReply*>(sender());

    if (!reply || bytesTotal <= 0)
        return;

    for (DownloadItem *item : downloads)
    {
        if (item->reply == reply)
        {
            int percentage =
                static_cast<int>(
                    (bytesReceived * 100) / bytesTotal);

            ui->downloadTableWidget
                ->item(item->row, 3)
                ->setText(
                    QString::number(percentage) + "%");

            break;
        }
    }
}
void MainWindow::downloadReadyRead()
{
    QNetworkReply *reply =
        qobject_cast<QNetworkReply*>(sender());

    if (!reply)
        return;

    for (DownloadItem *item : downloads)
    {
        if (item->reply == reply)
        {
            if (item->file)
            {
                item->file->write(
                    reply->readAll());
            }

            break;
        }
    }
}
void MainWindow::downloadFinished()
{
    QNetworkReply *reply =
        qobject_cast<QNetworkReply*>(sender());

    if (!reply)
        return;

    for (DownloadItem *item : downloads)
    {
        if (item->reply == reply)
        {
            if (item->file)
            {
                item->file->write(
                    reply->readAll());

                item->file->close();

                delete item->file;
                item->file = nullptr;
            }

            if (reply->error() == QNetworkReply::NoError)
            {
                ui->downloadTableWidget
                    ->item(item->row, 2)
                    ->setText("Completed");

                ui->downloadTableWidget
                    ->item(item->row, 3)
                    ->setText("100%");
            }
            else
            {
                ui->downloadTableWidget
                    ->item(item->row, 2)
                    ->setText("Failed");

                ui->downloadTableWidget
                    ->item(item->row, 3)
                    ->setText("0%");
            }

            reply->deleteLater();

            item->reply = nullptr;

            break;
        }
    }
}
void MainWindow::on_removeButton_clicked()
{
    int row =
        ui->downloadTableWidget->currentRow();

    if (row < 0 || row >= downloads.size())
        return;

    DownloadItem *item = downloads[row];

    if (item->reply)
        item->reply->abort();

    if (item->file)
    {
        item->file->close();
        delete item->file;
    }

    delete item;

    downloads.removeAt(row);

    ui->downloadTableWidget->removeRow(row);


    for (int i = row; i < downloads.size(); ++i)
        downloads[i]->row = i;
}
void MainWindow::on_clearButton_clicked()
{
    for (DownloadItem *item : downloads)
    {
        if (item->reply)
            item->reply->abort();

        if (item->file)
        {
            item->file->close();
            delete item->file;
        }

        delete item;
    }

    downloads.clear();

    ui->downloadTableWidget->setRowCount(0);
}
QString MainWindow::getFileName(const QUrl &url)
{
    QString path =
        url.path();

    QFileInfo info(path);

    return info.fileName();
}

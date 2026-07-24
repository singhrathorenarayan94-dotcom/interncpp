#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QMessageBox>
#include <QProgressDialog>
#include <QCoreApplication>
#include <QThread>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    ui->saveButton->setEnabled(false);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_readButton_clicked()
{
    QString selectedFileName = QFileDialog::getOpenFileName(
        this,
        "Open XML File",
        "",
        "XML Files (*.xml)"
        );

    if (selectedFileName.isEmpty())
        return;

    QFile xmlFile(selectedFileName);

    if (!xmlFile.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        QMessageBox::warning(this, "Error", "Unable to open file.");
        return;
    }

    QTextStream inputStream(&xmlFile);
    xmlContent = inputStream.readAll();
    xmlFile.close();

    ui->xmlTextEdit->setPlainText(xmlContent);

    ui->saveButton->setEnabled(true);
}

void MainWindow::on_saveButton_clicked()
{
    QString selectedFileName = QFileDialog::getSaveFileName(
        this,
        "Save XML File",
        "",
        "XML Files (*.xml)"
        );

    if (selectedFileName.isEmpty())
        return;

    QFile xmlFile(selectedFileName);

    if (!xmlFile.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        QMessageBox::warning(this, "Error", "Unable to save file.");
        return;
    }

    // Progress Dialog
    QProgressDialog progress("Saving XML File...", "", 0, 100, this);
    progress.setWindowTitle("Saving");
    progress.setCancelButton(nullptr);
    progress.setMinimumDuration(0);

    QTextStream outputStream(&xmlFile);

    QString data = ui->xmlTextEdit->toPlainText();

    for (int i = 0; i <= 100; i += 10)
    {
        progress.setValue(i);
        QCoreApplication::processEvents();
        QThread::msleep(30);
    }

    outputStream << data;

    xmlFile.close();

    progress.setValue(100);

    QMessageBox::information(this,"Success","File saved successfully.");
}
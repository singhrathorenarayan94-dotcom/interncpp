#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QMessageBox>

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
    QString fileName = QFileDialog::getOpenFileName(
        this,
        "Open XML File",
        "",
        "XML Files (*.xml)"
        );

    if (fileName.isEmpty())
        return;

    QFile file(fileName);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        QMessageBox::warning(this, "Error", "Unable to open file.");
        return;
    }

    QTextStream in(&file);
    xmlContent = in.readAll();
    file.close();

    ui->xmlTextEdit->setPlainText(xmlContent);

    ui->saveButton->setEnabled(true);
}

void MainWindow::on_saveButton_clicked()
{
    QString fileName = QFileDialog::getSaveFileName(
        this,
        "Save XML File",
        "",
        "XML Files (*.xml)"
        );

    if (fileName.isEmpty())
        return;

    QFile file(fileName);

    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        QMessageBox::warning(this, "Error", "Unable to save file.");
        return;
    }

    QTextStream out(&file);
    out << ui->xmlTextEdit->toPlainText();

    file.close();

    QMessageBox::information(this, "Success", "File saved successfully.");
}
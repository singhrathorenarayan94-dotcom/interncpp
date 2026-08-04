#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QFile>
#include <QXmlStreamReader>
#include <QXmlStreamWriter>
#include <QMessageBox>
#include <QTableWidgetItem>
#include <QFileDialog>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    ui->assignmentTableWidget->setColumnCount(2);

    QStringList headers;
    headers << "Signal" << "Component";
    ui->assignmentTableWidget->setHorizontalHeaderLabels(headers);

    loadSignals();
    loadComponents();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::loadSignals()
{
    QFile file("config/signals.xml");

    if(!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        QMessageBox::warning(this, "Error", "Cannot open signals.xml");
        return;
    }

    QXmlStreamReader xml(&file);

    while(!xml.atEnd())
    {
        xml.readNext();

        if(xml.isStartElement() && xml.name() == "Signal")
        {
            ui->signalComboBox->addItem(xml.readElementText());
        }
    }

    file.close();
}

void MainWindow::loadComponents()
{
    QFile file("config/components.xml");

    if(!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        QMessageBox::warning(this, "Error", "Cannot open components.xml");
        return;
    }

    QXmlStreamReader xml(&file);

    while(!xml.atEnd())
    {
        xml.readNext();

        if(xml.isStartElement() && xml.name() == "Component")
        {
            ui->componentComboBox->addItem(xml.readElementText());
        }
    }

    file.close();
}

void MainWindow::on_assignButton_clicked()
{
    QString signal = ui->signalComboBox->currentText();
    QString component = ui->componentComboBox->currentText();

    if(signal.isEmpty() || component.isEmpty())
    {
        QMessageBox::warning(this,
                             "Warning",
                             "Select Signal and Component");
        return;
    }

    int row = ui->assignmentTableWidget->rowCount();

    ui->assignmentTableWidget->insertRow(row);
    ui->assignmentTableWidget->setItem(row, 0, new QTableWidgetItem(signal));
    ui->assignmentTableWidget->setItem(row, 1, new QTableWidgetItem(component));
}

void MainWindow::on_deleteButton_clicked()
{
    int row = ui->assignmentTableWidget->currentRow();

    if(row < 0)
    {
        QMessageBox::warning(this,
                             "Warning",
                             "Select a row first");
        return;
    }

    ui->assignmentTableWidget->removeRow(row);
}

void MainWindow::on_validateButton_clicked()
{
    int rows = ui->assignmentTableWidget->rowCount();

    if(rows == 0)
    {
        QMessageBox::warning(this,
                             "Invalid",
                             "No signal assignment found");
        return;
    }

    for(int i = 0; i < rows; i++)
    {
        if(ui->assignmentTableWidget->item(i,0) == nullptr ||
            ui->assignmentTableWidget->item(i,1) == nullptr)
        {
            QMessageBox::warning(this,
                                 "Invalid",
                                 "Empty assignment found");
            return;
        }
    }

    QMessageBox::information(this,
                             "Validation",
                             "Configuration is valid");
}

void MainWindow::on_saveButton_clicked()
{
    QString fileName = QFileDialog::getSaveFileName(
        this,
        "Save Configuration",
        "",
        "XML Files (*.xml)");

    if(fileName.isEmpty())
        return;

    QFile file(fileName);

    if(!file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        QMessageBox::warning(this,
                             "Error",
                             "Cannot save file");
        return;
    }

    QXmlStreamWriter xml(&file);

    xml.setAutoFormatting(true);

    xml.writeStartDocument();
    xml.writeStartElement("Configuration");

    int rows = ui->assignmentTableWidget->rowCount();

    for(int i = 0; i < rows; i++)
    {
        QString signal =
            ui->assignmentTableWidget->item(i,0)->text();

        QString component =
            ui->assignmentTableWidget->item(i,1)->text();

        xml.writeStartElement("Assignment");

        xml.writeTextElement("Signal", signal);
        xml.writeTextElement("Component", component);

        xml.writeEndElement();
    }

    xml.writeEndElement();
    xml.writeEndDocument();

    file.close();

    QMessageBox::information(this,
                             "Success",
                             "Configuration Saved");
}

void MainWindow::on_loadButton_clicked()
{
    QString fileName = QFileDialog::getOpenFileName(
        this,
        "Load Configuration",
        "",
        "XML Files (*.xml)");

    if(fileName.isEmpty())
        return;

    QFile file(fileName);

    if(!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        QMessageBox::warning(this,
                             "Error",
                             "Cannot open file");
        return;
    }

    QXmlStreamReader xml(&file);

    ui->assignmentTableWidget->setRowCount(0);

    while(!xml.atEnd())
    {
        xml.readNext();

        if(xml.isStartElement() &&
            xml.name() == "Assignment")
        {
            QString signal;
            QString component;

            while(!(xml.isEndElement() &&
                     xml.name() == "Assignment"))
            {
                xml.readNext();

                if(xml.isStartElement() &&
                    xml.name() == "Signal")
                {
                    signal = xml.readElementText();
                }

                if(xml.isStartElement() &&
                    xml.name() == "Component")
                {
                    component = xml.readElementText();
                }
            }

            int row = ui->assignmentTableWidget->rowCount();

            ui->assignmentTableWidget->insertRow(row);

            ui->assignmentTableWidget->setItem(
                row,
                0,
                new QTableWidgetItem(signal));

            ui->assignmentTableWidget->setItem(
                row,
                1,
                new QTableWidgetItem(component));
        }
    }

    file.close();

    QMessageBox::information(this,
                             "Success",
                             "Configuration Loaded");
}

void MainWindow::on_assignmentTableWidget_cellClicked(int row, int column)
{
    Q_UNUSED(column);

    if(ui->assignmentTableWidget->item(row,0) == nullptr ||
        ui->assignmentTableWidget->item(row,1) == nullptr)
    {
        return;
    }

    ui->signalComboBox->setCurrentText(
        ui->assignmentTableWidget->item(row,0)->text());

    ui->componentComboBox->setCurrentText(
        ui->assignmentTableWidget->item(row,1)->text());
}

void MainWindow::on_editButton_clicked()
{
    int row = ui->assignmentTableWidget->currentRow();

    if(row < 0)
    {
        QMessageBox::warning(this,
                             "Warning",
                             "Select a row first");
        return;
    }

    QString signal = ui->signalComboBox->currentText();
    QString component = ui->componentComboBox->currentText();

    ui->assignmentTableWidget->setItem(
        row,
        0,
        new QTableWidgetItem(signal));

    ui->assignmentTableWidget->setItem(
        row,
        1,
        new QTableWidgetItem(component));

    QMessageBox::information(this,
                             "Success",
                             "Assignment Updated");
}
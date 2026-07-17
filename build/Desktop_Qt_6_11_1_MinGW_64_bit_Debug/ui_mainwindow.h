/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.11.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPlainTextEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QLabel *label;
    QLabel *label_2;
    QLabel *label_3;
    QPushButton *readButton;
    QPushButton *saveButton;
    QPlainTextEdit *xmlTextEdit;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(800, 600);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        label = new QLabel(centralwidget);
        label->setObjectName("label");
        label->setGeometry(QRect(40, 20, 191, 31));
        QFont font;
        font.setPointSize(14);
        font.setBold(true);
        label->setFont(font);
        label_2 = new QLabel(centralwidget);
        label_2->setObjectName("label_2");
        label_2->setGeometry(QRect(38, 70, 171, 16));
        QFont font1;
        font1.setPointSize(11);
        font1.setItalic(true);
        label_2->setFont(font1);
        label_3 = new QLabel(centralwidget);
        label_3->setObjectName("label_3");
        label_3->setGeometry(QRect(260, 100, 291, 31));
        QFont font2;
        font2.setPointSize(11);
        font2.setBold(true);
        label_3->setFont(font2);
        readButton = new QPushButton(centralwidget);
        readButton->setObjectName("readButton");
        readButton->setGeometry(QRect(150, 160, 91, 31));
        saveButton = new QPushButton(centralwidget);
        saveButton->setObjectName("saveButton");
        saveButton->setEnabled(false);
        saveButton->setGeometry(QRect(500, 160, 81, 31));
        xmlTextEdit = new QPlainTextEdit(centralwidget);
        xmlTextEdit->setObjectName("xmlTextEdit");
        xmlTextEdit->setGeometry(QRect(10, 200, 781, 481));
        xmlTextEdit->setReadOnly(true);
        MainWindow->setCentralWidget(centralwidget);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "xml file parser", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", "Xml File Parser ", nullptr));
        label_2->setText(QCoreApplication::translate("MainWindow", "> Read and Save Xml files .", nullptr));
        label_3->setText(QCoreApplication::translate("MainWindow", "Select the file which you want to select .", nullptr));
        readButton->setText(QCoreApplication::translate("MainWindow", "READ FILE", nullptr));
        saveButton->setText(QCoreApplication::translate("MainWindow", "SAVE FILE", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H

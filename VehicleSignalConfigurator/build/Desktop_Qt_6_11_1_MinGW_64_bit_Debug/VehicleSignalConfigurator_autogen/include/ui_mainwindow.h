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
#include <QtWidgets/QComboBox>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QLabel *label;
    QLabel *componentLabel;
    QComboBox *signalComboBox;
    QComboBox *componentComboBox;
    QLabel *signalLabel;
    QPushButton *assignButton;
    QTableWidget *assignmentTableWidget;
    QPushButton *editButton;
    QPushButton *deleteButton;
    QPushButton *validateButton;
    QPushButton *saveButton;
    QPushButton *loadButton;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(946, 799);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        label = new QLabel(centralwidget);
        label->setObjectName("label");
        label->setGeometry(QRect(10, 0, 271, 31));
        QFont font;
        font.setPointSize(12);
        font.setBold(true);
        label->setFont(font);
        componentLabel = new QLabel(centralwidget);
        componentLabel->setObjectName("componentLabel");
        componentLabel->setGeometry(QRect(30, 90, 111, 31));
        signalComboBox = new QComboBox(centralwidget);
        signalComboBox->setObjectName("signalComboBox");
        signalComboBox->setGeometry(QRect(30, 60, 101, 31));
        componentComboBox = new QComboBox(centralwidget);
        componentComboBox->setObjectName("componentComboBox");
        componentComboBox->setGeometry(QRect(30, 120, 101, 31));
        signalLabel = new QLabel(centralwidget);
        signalLabel->setObjectName("signalLabel");
        signalLabel->setGeometry(QRect(30, 30, 101, 31));
        assignButton = new QPushButton(centralwidget);
        assignButton->setObjectName("assignButton");
        assignButton->setGeometry(QRect(30, 160, 101, 41));
        assignmentTableWidget = new QTableWidget(centralwidget);
        if (assignmentTableWidget->columnCount() < 2)
            assignmentTableWidget->setColumnCount(2);
        assignmentTableWidget->setObjectName("assignmentTableWidget");
        assignmentTableWidget->setGeometry(QRect(30, 210, 271, 291));
        assignmentTableWidget->setColumnCount(2);
        editButton = new QPushButton(centralwidget);
        editButton->setObjectName("editButton");
        editButton->setGeometry(QRect(20, 530, 81, 31));
        deleteButton = new QPushButton(centralwidget);
        deleteButton->setObjectName("deleteButton");
        deleteButton->setGeometry(QRect(110, 530, 81, 31));
        validateButton = new QPushButton(centralwidget);
        validateButton->setObjectName("validateButton");
        validateButton->setGeometry(QRect(200, 530, 71, 31));
        saveButton = new QPushButton(centralwidget);
        saveButton->setObjectName("saveButton");
        saveButton->setGeometry(QRect(280, 530, 81, 31));
        loadButton = new QPushButton(centralwidget);
        loadButton->setObjectName("loadButton");
        loadButton->setGeometry(QRect(370, 530, 81, 31));
        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 946, 22));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", " Vehicle Signal Configuration Tool", nullptr));
        componentLabel->setText(QCoreApplication::translate("MainWindow", "Cluster Component", nullptr));
        signalLabel->setText(QCoreApplication::translate("MainWindow", "Vehicle Signal", nullptr));
        assignButton->setText(QCoreApplication::translate("MainWindow", "Assign", nullptr));
        editButton->setText(QCoreApplication::translate("MainWindow", "Edit", nullptr));
        deleteButton->setText(QCoreApplication::translate("MainWindow", "Remove", nullptr));
        validateButton->setText(QCoreApplication::translate("MainWindow", "Validate", nullptr));
        saveButton->setText(QCoreApplication::translate("MainWindow", "Save", nullptr));
        loadButton->setText(QCoreApplication::translate("MainWindow", "Load", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H

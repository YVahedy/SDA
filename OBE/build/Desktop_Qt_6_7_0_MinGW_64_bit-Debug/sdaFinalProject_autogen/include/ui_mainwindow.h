/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.7.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QStackedWidget *stackedWidget;
    QWidget *user;
    QGroupBox *groupBox;
    QVBoxLayout *verticalLayout_2;
    QHBoxLayout *horizontalLayout_3;
    QRadioButton *ACADEMIC_OFFICER;
    QRadioButton *TEACHER;
    QPushButton *pushButtonuType;
    QLabel *Heading_User;
    QWidget *programs;
    QLabel *choose;
    QLabel *available;
    QGroupBox *groupBox_addItem;
    QPushButton *pushButton_addItem;
    QStackedWidget *stackedWidget_add;
    QWidget *page_3;
    QWidget *layoutWidget_2;
    QHBoxLayout *horizontalLayout_4;
    QLabel *newItemLabel;
    QLineEdit *newItemLineEdit;
    QWidget *page_4;
    QWidget *layoutWidget;
    QHBoxLayout *horizontalLayout;
    QLabel *newEvalLabel;
    QComboBox *comboBoxAddEval;
    QStackedWidget *stackedWidget_add_2;
    QWidget *page_8;
    QWidget *layoutWidget_7;
    QHBoxLayout *horizontalLayout_10;
    QLabel *newcourseLabel;
    QLineEdit *newcourseLineEdit;
    QWidget *page_9;
    QWidget *layoutWidget1;
    QHBoxLayout *horizontalLayout_6;
    QLabel *newQ_CLOLabel;
    QComboBox *comboBoxAdd_CLO;
    QListWidget *listWidget_items;
    QLabel *Heading_generic;
    QPushButton *pushButton_selectItem;
    QPushButton *pushButton_back;
    QGroupBox *groupBox_updateItem;
    QPushButton *pushButton_updateItem;
    QStackedWidget *stackedWidget_update;
    QWidget *page_5;
    QWidget *layoutWidget_3;
    QHBoxLayout *horizontalLayout_5;
    QLabel *updateItemLabel;
    QLineEdit *updateItemLineEdit;
    QWidget *page_6;
    QWidget *layoutWidget2;
    QHBoxLayout *horizontalLayout_2;
    QLabel *updateEvalLabel;
    QComboBox *comboBoxUpdEval;
    QStackedWidget *stackedWidget_update_2;
    QWidget *page_10;
    QWidget *layoutWidget_8;
    QHBoxLayout *horizontalLayout_11;
    QLabel *updatecourseLabel;
    QLineEdit *updatecourseLineEdit;
    QWidget *page_11;
    QWidget *layoutWidget_4;
    QHBoxLayout *horizontalLayout_7;
    QLabel *updateQ_CLOLabel;
    QComboBox *comboBoxUpdate_CLO;
    QPushButton *pushButtonDelete;
    QPushButton *pushButtonEvaluations;
    QPushButton *checkTested;
    QWidget *page_7;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(800, 480);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        stackedWidget = new QStackedWidget(centralwidget);
        stackedWidget->setObjectName("stackedWidget");
        stackedWidget->setGeometry(QRect(0, 0, 800, 480));
        stackedWidget->setStyleSheet(QString::fromUtf8("background-image: url(:/res/background.jpg);"));
        user = new QWidget();
        user->setObjectName("user");
        groupBox = new QGroupBox(user);
        groupBox->setObjectName("groupBox");
        groupBox->setGeometry(QRect(210, 140, 381, 111));
        QFont font;
        font.setFamilies({QString::fromUtf8("Times New Roman")});
        font.setPointSize(16);
        font.setBold(true);
        groupBox->setFont(font);
        verticalLayout_2 = new QVBoxLayout(groupBox);
        verticalLayout_2->setObjectName("verticalLayout_2");
        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName("horizontalLayout_3");
        ACADEMIC_OFFICER = new QRadioButton(groupBox);
        ACADEMIC_OFFICER->setObjectName("ACADEMIC_OFFICER");
        QFont font1;
        font1.setFamilies({QString::fromUtf8("Times New Roman")});
        font1.setPointSize(12);
        font1.setBold(false);
        ACADEMIC_OFFICER->setFont(font1);

        horizontalLayout_3->addWidget(ACADEMIC_OFFICER);

        TEACHER = new QRadioButton(groupBox);
        TEACHER->setObjectName("TEACHER");
        TEACHER->setFont(font1);

        horizontalLayout_3->addWidget(TEACHER);


        verticalLayout_2->addLayout(horizontalLayout_3);

        pushButtonuType = new QPushButton(groupBox);
        pushButtonuType->setObjectName("pushButtonuType");
        QPalette palette;
        QBrush brush(QColor(0, 85, 0, 255));
        brush.setStyle(Qt::SolidPattern);
        palette.setBrush(QPalette::Active, QPalette::Button, brush);
        palette.setBrush(QPalette::Inactive, QPalette::Button, brush);
        palette.setBrush(QPalette::Disabled, QPalette::Button, brush);
        pushButtonuType->setPalette(palette);

        verticalLayout_2->addWidget(pushButtonuType);

        Heading_User = new QLabel(user);
        Heading_User->setObjectName("Heading_User");
        Heading_User->setGeometry(QRect(300, 10, 191, 20));
        QFont font2;
        font2.setFamilies({QString::fromUtf8("Stencil")});
        font2.setPointSize(22);
        Heading_User->setFont(font2);
        Heading_User->setAlignment(Qt::AlignCenter);
        stackedWidget->addWidget(user);
        programs = new QWidget();
        programs->setObjectName("programs");
        choose = new QLabel(programs);
        choose->setObjectName("choose");
        choose->setGeometry(QRect(10, 320, 301, 20));
        QFont font3;
        font3.setFamilies({QString::fromUtf8("Stencil")});
        font3.setPointSize(18);
        choose->setFont(font3);
        choose->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);
        available = new QLabel(programs);
        available->setObjectName("available");
        available->setGeometry(QRect(10, 50, 411, 20));
        available->setFont(font3);
        available->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);
        groupBox_addItem = new QGroupBox(programs);
        groupBox_addItem->setObjectName("groupBox_addItem");
        groupBox_addItem->setGeometry(QRect(391, 50, 401, 131));
        QFont font4;
        font4.setFamilies({QString::fromUtf8("Stencil")});
        font4.setPointSize(16);
        groupBox_addItem->setFont(font4);
        pushButton_addItem = new QPushButton(groupBox_addItem);
        pushButton_addItem->setObjectName("pushButton_addItem");
        pushButton_addItem->setGeometry(QRect(300, 100, 80, 18));
        QPalette palette1;
        palette1.setBrush(QPalette::Active, QPalette::Button, brush);
        palette1.setBrush(QPalette::Active, QPalette::Light, brush);
        palette1.setBrush(QPalette::Active, QPalette::Base, brush);
        palette1.setBrush(QPalette::Active, QPalette::Highlight, brush);
        palette1.setBrush(QPalette::Inactive, QPalette::Button, brush);
        palette1.setBrush(QPalette::Inactive, QPalette::Light, brush);
        palette1.setBrush(QPalette::Inactive, QPalette::Base, brush);
        palette1.setBrush(QPalette::Inactive, QPalette::Highlight, brush);
        palette1.setBrush(QPalette::Disabled, QPalette::Button, brush);
        palette1.setBrush(QPalette::Disabled, QPalette::Light, brush);
        pushButton_addItem->setPalette(palette1);
        stackedWidget_add = new QStackedWidget(groupBox_addItem);
        stackedWidget_add->setObjectName("stackedWidget_add");
        stackedWidget_add->setGeometry(QRect(20, 30, 371, 41));
        page_3 = new QWidget();
        page_3->setObjectName("page_3");
        layoutWidget_2 = new QWidget(page_3);
        layoutWidget_2->setObjectName("layoutWidget_2");
        layoutWidget_2->setGeometry(QRect(0, 10, 361, 24));
        horizontalLayout_4 = new QHBoxLayout(layoutWidget_2);
        horizontalLayout_4->setObjectName("horizontalLayout_4");
        horizontalLayout_4->setContentsMargins(0, 0, 0, 0);
        newItemLabel = new QLabel(layoutWidget_2);
        newItemLabel->setObjectName("newItemLabel");
        QFont font5;
        font5.setFamilies({QString::fromUtf8("Stencil")});
        font5.setPointSize(12);
        newItemLabel->setFont(font5);

        horizontalLayout_4->addWidget(newItemLabel);

        newItemLineEdit = new QLineEdit(layoutWidget_2);
        newItemLineEdit->setObjectName("newItemLineEdit");
        newItemLineEdit->setFont(font5);
        newItemLineEdit->setStyleSheet(QString::fromUtf8("background-color:rgb(255,255,255);"));

        horizontalLayout_4->addWidget(newItemLineEdit);

        stackedWidget_add->addWidget(page_3);
        page_4 = new QWidget();
        page_4->setObjectName("page_4");
        layoutWidget = new QWidget(page_4);
        layoutWidget->setObjectName("layoutWidget");
        layoutWidget->setGeometry(QRect(0, 10, 361, 21));
        horizontalLayout = new QHBoxLayout(layoutWidget);
        horizontalLayout->setObjectName("horizontalLayout");
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        newEvalLabel = new QLabel(layoutWidget);
        newEvalLabel->setObjectName("newEvalLabel");
        newEvalLabel->setFont(font5);

        horizontalLayout->addWidget(newEvalLabel);

        comboBoxAddEval = new QComboBox(layoutWidget);
        comboBoxAddEval->setObjectName("comboBoxAddEval");

        horizontalLayout->addWidget(comboBoxAddEval);

        stackedWidget_add->addWidget(page_4);
        stackedWidget_add_2 = new QStackedWidget(groupBox_addItem);
        stackedWidget_add_2->setObjectName("stackedWidget_add_2");
        stackedWidget_add_2->setGeometry(QRect(20, 70, 371, 31));
        page_8 = new QWidget();
        page_8->setObjectName("page_8");
        layoutWidget_7 = new QWidget(page_8);
        layoutWidget_7->setObjectName("layoutWidget_7");
        layoutWidget_7->setGeometry(QRect(0, 0, 361, 24));
        horizontalLayout_10 = new QHBoxLayout(layoutWidget_7);
        horizontalLayout_10->setObjectName("horizontalLayout_10");
        horizontalLayout_10->setContentsMargins(0, 0, 0, 0);
        newcourseLabel = new QLabel(layoutWidget_7);
        newcourseLabel->setObjectName("newcourseLabel");
        newcourseLabel->setFont(font5);

        horizontalLayout_10->addWidget(newcourseLabel);

        newcourseLineEdit = new QLineEdit(layoutWidget_7);
        newcourseLineEdit->setObjectName("newcourseLineEdit");
        newcourseLineEdit->setFont(font5);
        newcourseLineEdit->setStyleSheet(QString::fromUtf8("background-color:rgb(255,255,255);"));

        horizontalLayout_10->addWidget(newcourseLineEdit);

        stackedWidget_add_2->addWidget(page_8);
        page_9 = new QWidget();
        page_9->setObjectName("page_9");
        layoutWidget1 = new QWidget(page_9);
        layoutWidget1->setObjectName("layoutWidget1");
        layoutWidget1->setGeometry(QRect(0, 0, 361, 21));
        horizontalLayout_6 = new QHBoxLayout(layoutWidget1);
        horizontalLayout_6->setObjectName("horizontalLayout_6");
        horizontalLayout_6->setContentsMargins(0, 0, 0, 0);
        newQ_CLOLabel = new QLabel(layoutWidget1);
        newQ_CLOLabel->setObjectName("newQ_CLOLabel");
        newQ_CLOLabel->setFont(font5);

        horizontalLayout_6->addWidget(newQ_CLOLabel);

        comboBoxAdd_CLO = new QComboBox(layoutWidget1);
        comboBoxAdd_CLO->setObjectName("comboBoxAdd_CLO");

        horizontalLayout_6->addWidget(comboBoxAdd_CLO);

        stackedWidget_add_2->addWidget(page_9);
        listWidget_items = new QListWidget(programs);
        listWidget_items->setObjectName("listWidget_items");
        listWidget_items->setGeometry(QRect(10, 70, 281, 241));
        Heading_generic = new QLabel(programs);
        Heading_generic->setObjectName("Heading_generic");
        Heading_generic->setGeometry(QRect(300, 10, 191, 20));
        Heading_generic->setFont(font2);
        Heading_generic->setAlignment(Qt::AlignCenter);
        pushButton_selectItem = new QPushButton(programs);
        pushButton_selectItem->setObjectName("pushButton_selectItem");
        pushButton_selectItem->setGeometry(QRect(710, 450, 80, 18));
        QPalette palette2;
        palette2.setBrush(QPalette::Active, QPalette::Button, brush);
        palette2.setBrush(QPalette::Active, QPalette::Light, brush);
        palette2.setBrush(QPalette::Active, QPalette::Base, brush);
        palette2.setBrush(QPalette::Active, QPalette::Highlight, brush);
        palette2.setBrush(QPalette::Inactive, QPalette::Button, brush);
        palette2.setBrush(QPalette::Inactive, QPalette::Light, brush);
        palette2.setBrush(QPalette::Inactive, QPalette::Base, brush);
        palette2.setBrush(QPalette::Inactive, QPalette::Highlight, brush);
        palette2.setBrush(QPalette::Disabled, QPalette::Button, brush);
        palette2.setBrush(QPalette::Disabled, QPalette::Light, brush);
        pushButton_selectItem->setPalette(palette2);
        pushButton_back = new QPushButton(programs);
        pushButton_back->setObjectName("pushButton_back");
        pushButton_back->setGeometry(QRect(10, 450, 80, 18));
        QPalette palette3;
        QBrush brush1(QColor(170, 0, 0, 255));
        brush1.setStyle(Qt::SolidPattern);
        palette3.setBrush(QPalette::Active, QPalette::Button, brush1);
        palette3.setBrush(QPalette::Active, QPalette::Light, brush);
        palette3.setBrush(QPalette::Active, QPalette::Base, brush1);
        palette3.setBrush(QPalette::Active, QPalette::Window, brush1);
        palette3.setBrush(QPalette::Active, QPalette::Highlight, brush);
        palette3.setBrush(QPalette::Inactive, QPalette::Button, brush1);
        palette3.setBrush(QPalette::Inactive, QPalette::Light, brush);
        palette3.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette3.setBrush(QPalette::Inactive, QPalette::Window, brush1);
        palette3.setBrush(QPalette::Inactive, QPalette::Highlight, brush);
        palette3.setBrush(QPalette::Disabled, QPalette::Button, brush1);
        palette3.setBrush(QPalette::Disabled, QPalette::Light, brush);
        palette3.setBrush(QPalette::Disabled, QPalette::Base, brush1);
        palette3.setBrush(QPalette::Disabled, QPalette::Window, brush1);
        pushButton_back->setPalette(palette3);
        pushButton_back->setStyleSheet(QString::fromUtf8("background-color: rgb(170, 0, 0);"));
        groupBox_updateItem = new QGroupBox(programs);
        groupBox_updateItem->setObjectName("groupBox_updateItem");
        groupBox_updateItem->setGeometry(QRect(391, 180, 401, 131));
        groupBox_updateItem->setFont(font4);
        pushButton_updateItem = new QPushButton(groupBox_updateItem);
        pushButton_updateItem->setObjectName("pushButton_updateItem");
        pushButton_updateItem->setGeometry(QRect(300, 100, 80, 18));
        QPalette palette4;
        palette4.setBrush(QPalette::Active, QPalette::Button, brush);
        palette4.setBrush(QPalette::Active, QPalette::Light, brush);
        palette4.setBrush(QPalette::Active, QPalette::Base, brush);
        palette4.setBrush(QPalette::Active, QPalette::Highlight, brush);
        palette4.setBrush(QPalette::Inactive, QPalette::Button, brush);
        palette4.setBrush(QPalette::Inactive, QPalette::Light, brush);
        palette4.setBrush(QPalette::Inactive, QPalette::Base, brush);
        palette4.setBrush(QPalette::Inactive, QPalette::Highlight, brush);
        palette4.setBrush(QPalette::Disabled, QPalette::Button, brush);
        palette4.setBrush(QPalette::Disabled, QPalette::Light, brush);
        pushButton_updateItem->setPalette(palette4);
        stackedWidget_update = new QStackedWidget(groupBox_updateItem);
        stackedWidget_update->setObjectName("stackedWidget_update");
        stackedWidget_update->setGeometry(QRect(10, 30, 381, 41));
        page_5 = new QWidget();
        page_5->setObjectName("page_5");
        layoutWidget_3 = new QWidget(page_5);
        layoutWidget_3->setObjectName("layoutWidget_3");
        layoutWidget_3->setGeometry(QRect(10, 10, 361, 24));
        horizontalLayout_5 = new QHBoxLayout(layoutWidget_3);
        horizontalLayout_5->setObjectName("horizontalLayout_5");
        horizontalLayout_5->setContentsMargins(0, 0, 0, 0);
        updateItemLabel = new QLabel(layoutWidget_3);
        updateItemLabel->setObjectName("updateItemLabel");
        updateItemLabel->setFont(font5);

        horizontalLayout_5->addWidget(updateItemLabel);

        updateItemLineEdit = new QLineEdit(layoutWidget_3);
        updateItemLineEdit->setObjectName("updateItemLineEdit");
        updateItemLineEdit->setFont(font5);
        updateItemLineEdit->setStyleSheet(QString::fromUtf8("background-color:rgb(255,255,255);"));

        horizontalLayout_5->addWidget(updateItemLineEdit);

        stackedWidget_update->addWidget(page_5);
        page_6 = new QWidget();
        page_6->setObjectName("page_6");
        layoutWidget2 = new QWidget(page_6);
        layoutWidget2->setObjectName("layoutWidget2");
        layoutWidget2->setGeometry(QRect(10, 10, 361, 21));
        horizontalLayout_2 = new QHBoxLayout(layoutWidget2);
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        horizontalLayout_2->setContentsMargins(0, 0, 0, 0);
        updateEvalLabel = new QLabel(layoutWidget2);
        updateEvalLabel->setObjectName("updateEvalLabel");
        updateEvalLabel->setFont(font5);

        horizontalLayout_2->addWidget(updateEvalLabel);

        comboBoxUpdEval = new QComboBox(layoutWidget2);
        comboBoxUpdEval->setObjectName("comboBoxUpdEval");

        horizontalLayout_2->addWidget(comboBoxUpdEval);

        stackedWidget_update->addWidget(page_6);
        stackedWidget_update_2 = new QStackedWidget(groupBox_updateItem);
        stackedWidget_update_2->setObjectName("stackedWidget_update_2");
        stackedWidget_update_2->setGeometry(QRect(20, 70, 371, 31));
        page_10 = new QWidget();
        page_10->setObjectName("page_10");
        layoutWidget_8 = new QWidget(page_10);
        layoutWidget_8->setObjectName("layoutWidget_8");
        layoutWidget_8->setGeometry(QRect(0, 0, 361, 24));
        horizontalLayout_11 = new QHBoxLayout(layoutWidget_8);
        horizontalLayout_11->setObjectName("horizontalLayout_11");
        horizontalLayout_11->setContentsMargins(0, 0, 0, 0);
        updatecourseLabel = new QLabel(layoutWidget_8);
        updatecourseLabel->setObjectName("updatecourseLabel");
        updatecourseLabel->setFont(font5);

        horizontalLayout_11->addWidget(updatecourseLabel);

        updatecourseLineEdit = new QLineEdit(layoutWidget_8);
        updatecourseLineEdit->setObjectName("updatecourseLineEdit");
        updatecourseLineEdit->setFont(font5);
        updatecourseLineEdit->setStyleSheet(QString::fromUtf8("background-color:rgb(255,255,255);"));

        horizontalLayout_11->addWidget(updatecourseLineEdit);

        stackedWidget_update_2->addWidget(page_10);
        page_11 = new QWidget();
        page_11->setObjectName("page_11");
        layoutWidget_4 = new QWidget(page_11);
        layoutWidget_4->setObjectName("layoutWidget_4");
        layoutWidget_4->setGeometry(QRect(0, 0, 361, 21));
        horizontalLayout_7 = new QHBoxLayout(layoutWidget_4);
        horizontalLayout_7->setObjectName("horizontalLayout_7");
        horizontalLayout_7->setContentsMargins(0, 0, 0, 0);
        updateQ_CLOLabel = new QLabel(layoutWidget_4);
        updateQ_CLOLabel->setObjectName("updateQ_CLOLabel");
        updateQ_CLOLabel->setFont(font5);

        horizontalLayout_7->addWidget(updateQ_CLOLabel);

        comboBoxUpdate_CLO = new QComboBox(layoutWidget_4);
        comboBoxUpdate_CLO->setObjectName("comboBoxUpdate_CLO");

        horizontalLayout_7->addWidget(comboBoxUpdate_CLO);

        stackedWidget_update_2->addWidget(page_11);
        pushButtonDelete = new QPushButton(programs);
        pushButtonDelete->setObjectName("pushButtonDelete");
        pushButtonDelete->setGeometry(QRect(300, 70, 61, 51));
        pushButtonDelete->setStyleSheet(QString::fromUtf8("background-color: rgb(170, 0, 0);\n"
"border-color: rgb(170, 0, 0);\n"
""));
        pushButtonEvaluations = new QPushButton(programs);
        pushButtonEvaluations->setObjectName("pushButtonEvaluations");
        pushButtonEvaluations->setGeometry(QRect(600, 320, 191, 31));
        pushButtonEvaluations->setStyleSheet(QString::fromUtf8("border-color: rgb(0, 0, 255);\n"
"background-color: rgb(0, 0, 255);"));
        checkTested = new QPushButton(programs);
        checkTested->setObjectName("checkTested");
        checkTested->setGeometry(QRect(300, 130, 61, 121));
        checkTested->setStyleSheet(QString::fromUtf8("background-color: rgb(0, 85, 0);"));
        stackedWidget->addWidget(programs);
        page_7 = new QWidget();
        page_7->setObjectName("page_7");
        stackedWidget->addWidget(page_7);
        MainWindow->setCentralWidget(centralwidget);

        retranslateUi(MainWindow);

        stackedWidget->setCurrentIndex(1);
        stackedWidget_add->setCurrentIndex(0);
        stackedWidget_add_2->setCurrentIndex(1);
        stackedWidget_update->setCurrentIndex(0);
        stackedWidget_update_2->setCurrentIndex(1);


        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        groupBox->setTitle(QCoreApplication::translate("MainWindow", "Select user type:", nullptr));
        ACADEMIC_OFFICER->setText(QCoreApplication::translate("MainWindow", "ACADEMIC_OFFICER", nullptr));
        TEACHER->setText(QCoreApplication::translate("MainWindow", "TEACHER", nullptr));
        pushButtonuType->setText(QCoreApplication::translate("MainWindow", "ENTER", nullptr));
        Heading_User->setText(QCoreApplication::translate("MainWindow", "OBE SYSTEM", nullptr));
        choose->setText(QCoreApplication::translate("MainWindow", "Choose a program", nullptr));
        available->setText(QCoreApplication::translate("MainWindow", "List of available programs:", nullptr));
        groupBox_addItem->setTitle(QCoreApplication::translate("MainWindow", "Add a new Program", nullptr));
        pushButton_addItem->setText(QCoreApplication::translate("MainWindow", "ENTER", nullptr));
        newItemLabel->setText(QCoreApplication::translate("MainWindow", "Program Name:", nullptr));
        newEvalLabel->setText(QCoreApplication::translate("MainWindow", "Evaluation Type:", nullptr));
        newcourseLabel->setText(QCoreApplication::translate("MainWindow", "Course Name:", nullptr));
        newQ_CLOLabel->setText(QCoreApplication::translate("MainWindow", "CLO:", nullptr));
        Heading_generic->setText(QCoreApplication::translate("MainWindow", "Program", nullptr));
        pushButton_selectItem->setText(QCoreApplication::translate("MainWindow", "NEXT", nullptr));
        pushButton_back->setText(QCoreApplication::translate("MainWindow", "BACK", nullptr));
        groupBox_updateItem->setTitle(QCoreApplication::translate("MainWindow", "Update selected Program", nullptr));
        pushButton_updateItem->setText(QCoreApplication::translate("MainWindow", "ENTER", nullptr));
        updateItemLabel->setText(QCoreApplication::translate("MainWindow", "Program Name:", nullptr));
        updateEvalLabel->setText(QCoreApplication::translate("MainWindow", "Evaluation Type:", nullptr));
        updatecourseLabel->setText(QCoreApplication::translate("MainWindow", "Course Name:", nullptr));
        updateQ_CLOLabel->setText(QCoreApplication::translate("MainWindow", "CLO:", nullptr));
        pushButtonDelete->setText(QCoreApplication::translate("MainWindow", "DELETE", nullptr));
        pushButtonEvaluations->setText(QCoreApplication::translate("MainWindow", "Go to Evaluations", nullptr));
        checkTested->setText(QCoreApplication::translate("MainWindow", "CHECK", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H

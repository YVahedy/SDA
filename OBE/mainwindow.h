#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <string>
#include "obe.h"
using namespace std;
QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    template <typename T>
    void listAvailable(string uType, T *t, string lookingFor);
    bool checkCLOTested(Course *course, int cloID);
    bool checkAllCLOsTested(Course *course);

private slots:
    void on_pushButtonuType_clicked();

    void on_pushButton_addItem_clicked();

    void on_pushButton_selectItem_clicked();

    void on_pushButton_back_clicked();

    void on_pushButton_updateItem_clicked();

    void on_pushButtonDelete_clicked();

    void on_pushButtonEvaluations_clicked();

    void on_checkTested_clicked();

private:
    Ui::MainWindow *ui;
    OBE obe;
};
#endif // MAINWINDOW_H

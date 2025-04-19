#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include "obe.h"
#include <cstdio>
#include <iostream>
using namespace std;

// GLOBAL VARIABLES to keep record of current user type and selected items
QString uType;
Program *selectedProgram;
PLO *selectedPLO;
Course *selectedCourse;
CLO *selectedCLO;
Evaluation *selectedEvaluation;
int ploIndex;

// GLOBAL FUNCTIONS
//  function to list available programs, PLOs, course or CLOs depending on passed parameter
template <typename T>
void MainWindow::listAvailable(string uType, T *t, string lookingFor)
{
    // clear listWidget_items
    ui->listWidget_items->clear();
    //in case of program, plo clo or course, show add item button for academic officer
    if (uType == "ACADEMIC_OFFICER")
    {
        ui->groupBox_addItem->show();
    }
    else
    {
        //add button is to be shown for Teacher only if window is Topic
        if (lookingFor != "Topic")
            ui->groupBox_addItem->hide();
    }
    //if no items available, show message and hide choose button, return if teacher
    if (t->getCount() == 0)
    {
        ui->available->setText(QString::fromStdString("No " + lookingFor + "s" + " Available."));
        ui->choose->hide();
        if (uType == "TEACHER")
            return;
    }
    else // if items available, show choose button and list items
    {
        ui->choose->show();
        ui->choose->setText(QString::fromStdString("Choose a " + lookingFor));
        ui->available->setText(QString::fromStdString("Available " + lookingFor + "s:"));
        // use t->listAll to set up "listWidget_items" in ui
        vector<string> names = t->listAll();
        for (int i = 0; i < names.size(); i++)
        {
            ui->listWidget_items->addItem(QString::fromStdString(names[i]));
        }
    }
}
// upon valid selection, moves to program selection window
void MainWindow::on_pushButtonuType_clicked()
{
    //if no user type selected, show warning
    if (!ui->ACADEMIC_OFFICER->isChecked() && !ui->TEACHER->isChecked())
    {
        QMessageBox::warning(this, "User Selection", "Select at least one type");
    }
    //if academic officer selected, show message and move to program selection window while showing add and update buttons
    else if (ui->ACADEMIC_OFFICER->isChecked())
    {
        uType = ui->ACADEMIC_OFFICER->text();
        QMessageBox::information(this, "User Type", "Your are proceeding as an academic officer");
        ui->stackedWidget->setCurrentIndex(1);
        ui->groupBox_addItem->show();
        ui->groupBox_updateItem->show();
        ui->pushButtonDelete->show();
    }
    else
    {
        //if teacher selected, show message and move to program selection window while hiding add and update buttons
        uType = ui->TEACHER->text();
        QMessageBox::information(this, "User Type", "Your are proceeding as a teacher");
        ui->stackedWidget->setCurrentIndex(1);
        ui->groupBox_addItem->hide();
        ui->groupBox_updateItem->hide();
        ui->pushButtonDelete->hide();
    }
    //initialize obe if not already done
    if (obe.getCount() == 0)
        obe.initPrograms();
    //list available programs
    listAvailable(uType.toStdString(), &obe, "Program");
    //change labels and hide unnecessary components until required
    ui->groupBox_addItem->setTitle("Add a Program");
    ui->newItemLabel->setText("Program Name:");
    ui->updateItemLabel->setText("Program Name:");
    ui->newcourseLabel->hide();
    ui->newcourseLineEdit->hide();
    ui->updatecourseLabel->hide();
    ui->updatecourseLineEdit->hide();
    ui->pushButtonEvaluations->hide();
    ui->checkTested->hide();
}
// when button to adds item to list is clicked
void MainWindow::on_pushButton_addItem_clicked()
{
    //get current window name and values of item and (course name if required)
    QString cw = ui->Heading_generic->text();
    QString itemValue = ui->newItemLineEdit->text();
    QString cName = ui->newcourseLineEdit->text();
    //clear line edits
    ui->newItemLineEdit->clear();
    //if no item value entered and window is not evaluation(because evaluation window has no line edit), show warning and return
    if (itemValue.isEmpty() && cw != "Evaluation")
    {
        QMessageBox::warning(this, cw, "Enter a " + cw);
        return;
    }
    //if window is program, add program to obe and save to file, then list available programs by calling listAvailable
    if (cw == "Program")
    {
        obe.add(itemValue.toStdString());
        obe.save("", 0, "");
        listAvailable(uType.toStdString(), &obe, "Program");
        return;
    }
    //if window is PLO, add PLO to selected program and save to file, then list available PLOs by calling listAvailable
    else if (cw == "PLO")
    {
        selectedProgram->add(itemValue.toStdString());
        selectedProgram->save("", 0, "");
        listAvailable(uType.toStdString(), selectedProgram, "PLO");
        return;
    }
    //if window is Course, add Course to selected PLO and save to file, then list available Courses by calling listAvailable
    else if (cw == "Course")
    {
        //if no course name entered, show warning and return
        if (cName.isEmpty())
        {
            QMessageBox::warning(this, cw, "Enter a Course Name");
            return;
        }
        string pname = selectedProgram->getName();
        selectedPLO->add(itemValue.toStdString(), cName.toStdString());
        selectedPLO->save(pname, ploIndex, "");
        listAvailable(uType.toStdString(), selectedPLO, "Course");
        ui->newcourseLineEdit->clear();
        return;
    }
    //if window is CLO, add CLO to selected Course and save to file, then list available CLOs by calling listAvailable
    else if (cw == "CLO")
    {
        string pname = selectedProgram->getName();
        string cCode = selectedCourse->getCode();
        selectedCourse->add(itemValue.toStdString());
        selectedCourse->save(pname, ploIndex, cCode);
        listAvailable(uType.toStdString(), selectedCourse, "CLO");
        return;
    }
    //if window is Topic, add Topic to selected CLO and save to file, then list available Topics by calling listAvailable
    else if (cw == "Topic")
    {
        string pname = selectedProgram->getName();
        string cCode = selectedCourse->getCode();
        int cloID = (selectedCLO->getID());
        selectedCLO->add(itemValue.toStdString());
        selectedCLO->save(pname, ploIndex, cCode, cloID);
        listAvailable(uType.toStdString(), selectedCLO, "Topic");
        return;
    }
    //if window is Evaluation
    else if (cw == "Evaluation")
    {
        //get selected evaluation type from comboBox(dropdown)
        itemValue = ui->comboBoxAddEval->currentText();
        string pname = selectedProgram->getName();
        string cCode = selectedCourse->getCode();
        //check if evaluation already exists, if yes show warning and return
        if (selectedCourse->checkEvaluationExists(itemValue.toStdString()))
        {
            QMessageBox::warning(this, "Evaluation", "Evaluation already exists.");
            return;
        }
        selectedCourse->addEvaluation(itemValue.toStdString());
        selectedCourse->saveEvaluation(selectedCourse->getEvaluationCount() - 1, pname, ploIndex, cCode);
        ui->choose->show();
        ui->available->setText("Available Evaluations:");
        ui->listWidget_items->clear();
        //list all evaluations (not calling listAvailable as it is a special case)
        vector<string> names = selectedCourse->listAllEvaluations();
        for (int i = 0; i < names.size(); i++)
        {
            ui->listWidget_items->addItem(QString::fromStdString(names[i]));
        }
        return;
    }
    //if window is Question
    else if (cw == "Question")
    {
        //get selected CLOindex from comboBox(dropdown)
        int cloIndex = ui->comboBoxAdd_CLO->currentIndex();
        int cloID = selectedCourse->get(cloIndex)->getID(); //get CLO ID to store in question
        string pname = selectedProgram->getName();
        string cCode = selectedCourse->getCode();
        string evalType = selectedEvaluation->getType(); //for saving file in 'evalType' directory
        selectedEvaluation->addQuestion(itemValue.toStdString(), cloID);
        selectedEvaluation->saveQuestions(pname, ploIndex, cCode, evalType);
        ui->choose->show();
        ui->available->setText("Available Questions:");
        ui->listWidget_items->clear();
        vector<Question> questions = selectedEvaluation->listAllQuestions(); //get all questions
        //list all questions (not calling listAvailable as it is a special case)
        for (int i = 0; i < questions.size(); i++)
        {
            ui->listWidget_items->addItem(QString::fromStdString(questions[i].getText()));
        }
        return;
    }
}
// checks if an item is selected and moves to next window (when 'next' button is clicked)
void MainWindow::on_pushButton_selectItem_clicked()
{
    QString current_window;
    current_window = ui->Heading_generic->text();    // getting current window name;
    if (ui->listWidget_items->currentItem() == NULL) // error display if no item selected
    {
        QMessageBox::warning(this, current_window + " Selection", "Select a " + current_window);
        return;
    }

    // changing window components depending on current window
    if (current_window == "Program")
    {
        selectedProgram = obe.get(ui->listWidget_items->currentRow());
        ui->Heading_generic->setText("PLO");
        // check if PLOs are initialized, if not then initialize
        if (selectedProgram->getCount() == 0)
            selectedProgram->initPLOs();
        ui->listWidget_items->clear();
        listAvailable(uType.toStdString(), selectedProgram, "PLO");
        current_window = "PLO";
    }
    else if (current_window == "PLO")
    {
        selectedPLO = selectedProgram->get(ui->listWidget_items->currentRow());
        ploIndex = selectedPLO->getID();
        ui->Heading_generic->setText("Course");
        // check if courses are initialized, if not then initialize
        if (selectedPLO->getCount() == 0)
            selectedPLO->initCourses(selectedProgram->getName(), ploIndex);
        ui->listWidget_items->clear();
        current_window = "Course";
        //course window has extra components, so show them
        ui->newcourseLabel->show();
        ui->newcourseLineEdit->show();
        ui->updatecourseLineEdit->show();
        ui->updatecourseLabel->show();
        ui->checkTested->show();
        listAvailable(uType.toStdString(), selectedPLO, "Course");
    }
    else if (current_window == "Course")
    {
        selectedCourse = selectedPLO->get(ui->listWidget_items->currentRow());
        ui->newcourseLabel->hide();
        ui->newcourseLineEdit->hide();
        ui->updatecourseLineEdit->hide();
        ui->updatecourseLabel->hide();
        // check if CLOs are initialized, if not then initialize
        if (selectedCourse->getCount() == 0)
            selectedCourse->initCLOs(selectedProgram->getName(), ploIndex, selectedCourse->getCode());
        ui->listWidget_items->clear();
        ui->Heading_generic->setText("CLO");
        current_window = "CLO";
        listAvailable(uType.toStdString(), selectedCourse, "CLO");
        // show evaluations button if user is teacher because onyl teacher can add evaluations
        if (uType == "TEACHER")
            ui->pushButtonEvaluations->show();
        // if academic officer then hide 'next' button because academic officer cannot move beyond clo window
        if (uType == "ACADEMIC_OFFICER")
        {
            ui->pushButton_selectItem->hide();
        }
    }
    else if (current_window == "CLO")
    {
        selectedCLO = selectedCourse->get(ui->listWidget_items->currentRow());
        // check if CLO has topics covered, then display
        if (selectedCLO->getCount() == 0)
        {
            selectedCLO->initTopics(selectedProgram->getName(), ploIndex, selectedCourse->getCode(), selectedCLO->getID());
        }
        ui->Heading_generic->setText("Topic");
        ui->listWidget_items->clear();
        listAvailable(uType.toStdString(), selectedCLO, "Topic");
        current_window = "Topic";
        ui->pushButton_selectItem->hide();
        ui->groupBox_addItem->show();
        ui->groupBox_updateItem->show();
        ui->pushButtonDelete->show();
        ui->choose->hide();
        ui->pushButtonEvaluations->hide();
        ui->checkTested->hide();
    }
    else if (current_window == "Evaluation")
    {
        int index = ui->listWidget_items->currentRow();
        selectedEvaluation = selectedCourse->getEvaluation(index);
        ui->Heading_generic->setText("Question");
        ui->listWidget_items->clear();
        ui->choose->hide();
        ui->pushButton_selectItem->hide();
        ui->pushButtonEvaluations->hide();
        ui->stackedWidget_add->setCurrentIndex(0);
        ui->stackedWidget_update->setCurrentIndex(0);
        ui->stackedWidget_add_2->setCurrentIndex(1);
        ui->stackedWidget_update_2->setCurrentIndex(1);
        current_window = "Question";
        // check if questions are initialized, if not then initialize
        if (selectedEvaluation->getQuestionCount() == 0)
        {
            selectedEvaluation->initQuestions(selectedProgram->getName(), ploIndex, selectedCourse->getCode(), selectedEvaluation->getType());
        }
        // list all questions if available otherwise show message
        if (selectedEvaluation->getQuestionCount() == 0)
        {
            ui->choose->hide();
            ui->available->setText("No Questions Available");
        }
        else
        {
            ui->choose->show();
            ui->available->setText("Available Questions:");
            vector<Question> questions = selectedEvaluation->listAllQuestions();
            for (int i = 0; i < questions.size(); i++)
            {
                ui->listWidget_items->addItem(QString::fromStdString(questions[i].getText()));
            }
        }
        // add clo options to comboBox(drowpdown) both update and add
        ui->comboBoxAdd_CLO->clear();
        ui->comboBoxUpdate_CLO->clear();
        for (int i = 0; i < selectedCourse->getCount(); i++)
        {
            ui->comboBoxAdd_CLO->addItem(QString::fromStdString(selectedCourse->get(i)->getDescription()));
            ui->comboBoxUpdate_CLO->addItem(QString::fromStdString(selectedCourse->get(i)->getDescription()));
        }
    }
    // resetting components and changing values according to window
    ui->groupBox_addItem->setTitle("Add a " + current_window);
    ui->groupBox_updateItem->setTitle("Update selected " + current_window);
    ui->choose->setText("Choose a " + current_window);
    ui->available->setText("Available " + current_window + "s:");
    // if window is Course, change labels and hide unnecessary components as course has extra components
    if (current_window == "Course")
    {
        ui->newItemLabel->setText("Course Code:");
        ui->updateItemLabel->setText("Couse Code:");
    }
    else
    {
        ui->newItemLabel->setText(current_window + ":");
        ui->updateItemLabel->setText(current_window + ":");
    }
}
// checks current window and moves to previous window,resetting components
void MainWindow::on_pushButton_back_clicked()
{
    QString current_window;
    current_window = ui->Heading_generic->text();
    if (current_window == "Program")
    {
        ui->stackedWidget->setCurrentIndex(0);
    }
    else if (current_window == "PLO")
    {
        ui->listWidget_items->clear();
        listAvailable(uType.toStdString(), &obe, "Program");
        current_window = "Program";
    }
    else if (current_window == "Course")
    {
        current_window = "PLO";
        ui->checkTested->hide();
        ui->listWidget_items->clear();
        listAvailable(uType.toStdString(), selectedProgram, "PLO");
        ui->newcourseLabel->hide();
        ui->newcourseLineEdit->hide();
        ui->updatecourseLineEdit->hide();
        ui->updatecourseLabel->hide();
    }
    else if (current_window == "CLO")
    {
        ui->newcourseLabel->show();
        ui->newcourseLineEdit->show();
        ui->updatecourseLineEdit->show();
        ui->updatecourseLabel->show();
        ui->listWidget_items->clear();
        // show evaluations button if user is teacher because only teacher can add evaluations
        if (uType == "TEACHER")
            ui->pushButtonEvaluations->show();
        listAvailable(uType.toStdString(), selectedPLO, "Course");
        current_window = "Course";
        ui->pushButtonEvaluations->hide();
        ui->pushButton_selectItem->show();
    }
    else if (current_window == "Topic")
    {
        ui->checkTested->show();
        ui->pushButton_selectItem->show();
        ui->groupBox_addItem->hide();
        ui->groupBox_updateItem->hide();
        ui->listWidget_items->clear();
        listAvailable(uType.toStdString(), selectedCourse, "CLO");
        current_window = "CLO";
        ui->pushButtonDelete->hide();
        // show evaluations button in any case because only teacher can go back from topic window
        ui->pushButtonEvaluations->show();
    }
    else if (current_window == "Evaluation")
    {
        //show button to checkTested CLOs
        ui->checkTested->show();
        ui->pushButton_selectItem->show();
        ui->groupBox_addItem->hide();
        ui->groupBox_updateItem->hide();
        ui->listWidget_items->clear();
        ui->stackedWidget_add->setCurrentIndex(0);
        ui->stackedWidget_update->setCurrentIndex(0);
        listAvailable(uType.toStdString(), selectedCourse, "CLO");
        current_window = "CLO";
        ui->pushButtonDelete->hide();
        ui->pushButtonEvaluations->show();
        ui->pushButtonDelete->hide();
    }
    else if (current_window == "Question")
    {
        ui->pushButton_selectItem->show();
        ui->listWidget_items->clear();
        ui->stackedWidget_add->setCurrentIndex(1);
        ui->stackedWidget_update->setCurrentIndex(1);
        ui->stackedWidget_add_2->setCurrentIndex(0);
        ui->stackedWidget_update_2->setCurrentIndex(0);
        current_window = "Evaluation";
        ui->choose->show();
        ui->available->setText("Available Evaluations:");
        // list all evaluations (not calling listAvailable as it is a special case)
        vector<string> names = selectedCourse->listAllEvaluations();
        for (int i = 0; i < names.size(); i++)
        {
            ui->listWidget_items->addItem(QString::fromStdString(names[i]));
        }
        ui->choose->setText(QString::fromStdString("Choose an Evaluation"));
        ui->groupBox_addItem->setTitle("Add an Evaluation");
        ui->groupBox_updateItem->setTitle("Update selected Evaluation");
    }

    // resetting components and changing values accorning to window
    ui->Heading_generic->setText(current_window);
    ui->available->setText("Available " + current_window + "s:");
    if (current_window == "Course")
    {
        ui->newItemLabel->setText("Course Code:");
        ui->updateItemLabel->setText("Course Code:");
    }
    else
    {
        ui->newItemLabel->setText(current_window + ":");
        ui->updateItemLabel->setText(current_window + ":");
    }

    ui->choose->setText("Choose a " + current_window);
    ui->groupBox_addItem->setTitle("Add a " + current_window);
    ui->groupBox_updateItem->setTitle("Update selected " + current_window);
}
// updates a selected item from listWidget_items
void MainWindow::on_pushButton_updateItem_clicked()
{
    QString current_window;
    current_window = ui->Heading_generic->text(); // getting current window name;
    QString itemValue = ui->updateItemLineEdit->text();
    QString cName = ui->updatecourseLineEdit->text();
    if (ui->listWidget_items->currentItem() == NULL) // error display if no item selected
    {
        QMessageBox::warning(this, current_window + " Selection", "Select a " + current_window + " to update.");
        return;
    }
    if (ui->updateItemLineEdit->text().isEmpty() && current_window != "Evaluation") // error display if no item entered for update
    {
        QMessageBox::warning(this, current_window + " Update", "Enter a new value to update.");
        return;
    }
    ui->updateItemLineEdit->clear();
    ui->updatecourseLineEdit->clear();
    if (current_window == "Program")
    {
        int index = ui->listWidget_items->currentRow();
        string oldname1 = obe.get(index)->getName();
        obe.update(index, itemValue.toStdString());
        obe.save("", 0, "");
        listAvailable(uType.toStdString(), &obe, "Program");
        // change program directory name if it exists
        string newname = itemValue.toStdString();

        if (rename(oldname1.c_str(), newname.c_str()) != 0)
            cout << "There was an error renaming the file." << endl;
        else
            cout << "File renamed successfully!" << endl;
        return;
    }
    else if (current_window == "PLO")
    {
        selectedProgram->update(ui->listWidget_items->currentRow(), itemValue.toStdString());
        selectedProgram->save("", 0, "");
        listAvailable(uType.toStdString(), selectedProgram, "PLO");
        return;
    }
    else if (current_window == "Course")
    {
        if (cName.isEmpty())
        {
            QMessageBox::warning(this, current_window + " Update", "Enter a new Course Name to update.");
            return;
        }
        int index = ui->listWidget_items->currentRow();
        string pname = selectedProgram->getName();
        // change directory name if it exists
        string oldname = pname + "/" + to_string(ploIndex) + "/" + selectedPLO->get(index)->getCode(); // old directory name(path)
        string newname = pname + "/" + to_string(ploIndex) + "/" + itemValue.toStdString(); // new directory name(path)
        if (rename(oldname.c_str(), newname.c_str()) != 0)
            cout << "There was an error renaming the file." << endl;
        else
            cout << "File renamed successfully!" << endl;
        selectedPLO->update(index, itemValue.toStdString(), cName.toStdString());
        selectedPLO->save(pname, ploIndex, "");
        listAvailable(uType.toStdString(), selectedPLO, "Course");
        return;
    }
    else if (current_window == "CLO")
    {
        string pname = selectedProgram->getName();
        string cCode = selectedCourse->getCode();
        selectedCourse->update(ui->listWidget_items->currentRow(), itemValue.toStdString());
        selectedCourse->save(pname, ploIndex, cCode);
        listAvailable(uType.toStdString(), selectedCourse, "CLO");
        return;
    }
    else if (current_window == "Topic")
    {
        string pname = selectedProgram->getName();
        string cCode = selectedCourse->getCode();
        int cloID = selectedCLO->getID();
        selectedCLO->update(ui->listWidget_items->currentRow(), itemValue.toStdString());
        selectedCLO->save(pname, ploIndex, cCode, cloID);
        listAvailable(uType.toStdString(), selectedCLO, "Topic");
        return;
    }
    else if (current_window == "Evaluation")
    {
        itemValue = ui->comboBoxUpdEval->currentText();
        int index = ui->listWidget_items->currentRow();
        string pname = selectedProgram->getName();
        string cCode = selectedCourse->getCode();
        // check if evaluation already exists, if yes show warning and return
        if (selectedCourse->checkEvaluationExists(itemValue.toStdString()))
        {
            QMessageBox::warning(this, "Evaluation", "Evaluation already exists.");
            return;
        }
        // change directory name if it exists
        string oldname = pname + "/" + to_string(ploIndex) + "/" + cCode + "/" + selectedCourse->getEvaluation(index)->getType();
        string newname = pname + "/" + to_string(ploIndex) + "/" + cCode + "/" + itemValue.toStdString();
        if (rename(oldname.c_str(), newname.c_str()) != 0)
            cout << "There was an error renaming the file." << endl;
        else
            cout << "File renamed successfully!" << endl;

        selectedCourse->updateEvaluation(index, itemValue.toStdString());
        selectedCourse->saveEvaluation(index, pname, ploIndex, cCode);
        ui->choose->show();
        ui->available->setText("Available Evaluations:");
        ui->listWidget_items->clear();
        // list all evaluations (not calling listAvailable as it is a special case)
        vector<string> names = selectedCourse->listAllEvaluations();
        for (int i = 0; i < names.size(); i++)
        {
            ui->listWidget_items->addItem(QString::fromStdString(names[i]));
        }
    }
    else if (current_window == "Question")
    {
        int index = ui->listWidget_items->currentRow();
        int cloIndex = ui->comboBoxUpdate_CLO->currentIndex();
        int cloID = selectedCourse->get(cloIndex)->getID();
        string pname = selectedProgram->getName();
        string cCode = selectedCourse->getCode();
        string evalType = selectedEvaluation->getType();
        selectedEvaluation->updateQuestion(index, itemValue.toStdString(), cloID);
        selectedEvaluation->saveQuestions(pname, ploIndex, cCode, evalType);
        ui->choose->show();
        ui->available->setText("Available Questions:");
        ui->listWidget_items->clear();
        // list all questions (not calling listAvailable as it is a special case)
        vector<Question> questions = selectedEvaluation->listAllQuestions();
        for (int i = 0; i < questions.size(); i++)
        {
            ui->listWidget_items->addItem(QString::fromStdString(questions[i].getText()));
        }
    }
}
// deletes selected item
void MainWindow::on_pushButtonDelete_clicked()
{
    QString current_window;
    current_window = ui->Heading_generic->text();    // getting current window name;
    if (ui->listWidget_items->currentItem() == NULL) // error display if no item selected
    {
        QMessageBox::warning(this, current_window + " Selection", "Select a " + current_window + " to delete.");
        return;
    }
    if (current_window == "Program")
    {
        int index = ui->listWidget_items->currentRow();
        // display confirmation message to delete
        QMessageBox::StandardButton reply;
        reply = QMessageBox::question(this, "Delete Program", "Are you sure you want to delete this program?",
                                      QMessageBox::Yes | QMessageBox::No);
        if (reply == QMessageBox::No)
            return;

        string name = obe.get(index)->getName(); // get program name to delete directory
        obe.remove(index);
        obe.save("", 0, "");
        listAvailable(uType.toStdString(), &obe, "Program");
        // remove program directory if it exists
        if (fs::exists(name))
        {
            fs::remove_all(name);
        }
        return;
    }
    else if (current_window == "PLO")
    {
        int index = ui->listWidget_items->currentRow();
        QMessageBox::StandardButton reply;
        reply = QMessageBox::question(this, "Delete PLO", "Are you sure you want to delete this PLO?",
                                      QMessageBox::Yes | QMessageBox::No);
        if (reply == QMessageBox::No)
            return;
        // remove directory with name as selected PLO id
        string ploID = to_string(selectedProgram->get(index)->getID());
        string pname = selectedProgram->getName();
        string path = pname + "/" + ploID;
        if (fs::exists(path))
        {
            fs::remove_all(path);
        }
        selectedProgram->remove(index);
        selectedProgram->save("", 0, "");
        listAvailable(uType.toStdString(), selectedProgram, "PLO");
        return;
    }
    else if (current_window == "Course")
    {
        QMessageBox::StandardButton reply;
        reply = QMessageBox::question(this, "Delete Course", "Are you sure you want to delete this Course?",
                                      QMessageBox::Yes | QMessageBox::No);
        if (reply == QMessageBox::No)
            return;
        int index = ui->listWidget_items->currentRow();
        string code = selectedPLO->get(index)->getCode();
        string pname = selectedProgram->getName();
        selectedPLO->remove(ui->listWidget_items->currentRow());
        selectedPLO->save(pname, ploIndex, "");
        listAvailable(uType.toStdString(), selectedPLO, "Course");
        // remove direcrory
        string path = pname + "/" + to_string(ploIndex) + "/" + code;
        if (fs::exists(path))
        {
            fs::remove_all(path);
        }
        return;
    }
    else if (current_window == "CLO")
    {
        QMessageBox::StandardButton reply;
        reply = QMessageBox::question(this, "Delete CLO", "Are you sure you want to delete this CLO?",
                                      QMessageBox::Yes | QMessageBox::No);
        if (reply == QMessageBox::No)
            return;
        string pname = selectedProgram->getName();
        string cCode = selectedCourse->getCode();
        int index = ui->listWidget_items->currentRow();
        // remove directory
        string path = pname + "/" + to_string(ploIndex) + "/" + cCode + "/" + to_string(selectedCourse->get(index)->getID());
        if (fs::exists(path))
        {
            fs::remove_all(path);
        }
        selectedCourse->remove(ui->listWidget_items->currentRow());
        selectedCourse->save(pname, ploIndex, cCode);
        listAvailable(uType.toStdString(), selectedCourse, "CLO");
        return;
    }
    else if (current_window == "Topic")
    {
        QMessageBox::StandardButton reply;
        reply = QMessageBox::question(this, "Delete Topic", "Are you sure you want to delete this Topic?",
                                      QMessageBox::Yes | QMessageBox::No);
        if (reply == QMessageBox::No)
            return;
        string pname = selectedProgram->getName();
        string cCode = selectedCourse->getCode();
        int cloID = selectedCLO->getID();
        int index = ui->listWidget_items->currentRow();
        selectedCLO->remove(index);
        selectedCLO->save(pname, ploIndex, cCode, cloID);
        listAvailable(uType.toStdString(), selectedCLO, "Topic");
        return;
    }
    else if (current_window == "Evaluation")
    {
        QMessageBox::StandardButton reply;
        reply = QMessageBox::question(this, "Delete Evaluation", "Are you sure you want to delete this Evaluation?",
                                      QMessageBox::Yes | QMessageBox::No);
        if (reply == QMessageBox::No)
            return;
        string pname = selectedProgram->getName();
        string cCode = selectedCourse->getCode();
        int index = ui->listWidget_items->currentRow();
        selectedCourse->removeEvaluation(index);
        selectedCourse->saveEvaluation(index, pname, ploIndex, cCode);
        ui->choose->show();
        ui->available->setText("Available Evaluations:");
        ui->listWidget_items->clear();
        if (selectedCourse->getEvaluationCount() == 0)
        {
            ui->choose->hide();
            ui->available->setText("No Evaluations Available");
        }
        else
        {
            vector<string> names = selectedCourse->listAllEvaluations();
            for (int i = 0; i < names.size(); i++)
            {
                ui->listWidget_items->addItem(QString::fromStdString(names[i]));
            }
        }
        // delete evaluation directory made with evaluation type
        string path = pname + "/" + to_string(ploIndex) + "/" + cCode + "/" + selectedCourse->getEvaluation(index)->getType();
        if (fs::exists(path))
        {
            fs::remove_all(path);
        }
        return;
    }
    else if (current_window == "Question")
    {
        QMessageBox::StandardButton reply;
        reply = QMessageBox::question(this, "Delete Question", "Are you sure you want to delete this Question?",
                                      QMessageBox::Yes | QMessageBox::No);
        if (reply == QMessageBox::No)
            return;
        string pname = selectedProgram->getName();
        string cCode = selectedCourse->getCode();
        string evalType = selectedEvaluation->getType();
        int index = ui->listWidget_items->currentRow();
        selectedEvaluation->removeQuestion(index);
        selectedEvaluation->saveQuestions(pname, ploIndex, cCode, evalType);
        ui->choose->show();
        ui->available->setText("Available Questions:");
        ui->listWidget_items->clear();
        vector<Question> questions = selectedEvaluation->listAllQuestions();
        for (int i = 0; i < questions.size(); i++)
        {
            ui->listWidget_items->addItem(QString::fromStdString(questions[i].getText()));
        }
        return;
    }
}
// going to evaluations when 'evaluations' button is clicked
void MainWindow::on_pushButtonEvaluations_clicked()
{
    ui->Heading_generic->setText("Evaluation");
    //changing groupboxes using stacked widgets
    ui->stackedWidget_add->setCurrentIndex(1);
    ui->stackedWidget_update->setCurrentIndex(1);
    ui->listWidget_items->clear();
    ui->pushButtonDelete->show();
    ui->choose->hide();
    ui->checkTested->hide();
    if (selectedCourse->getEvaluationCount() == 0)
    {
        selectedCourse->initEvaluations(selectedProgram->getName(), ploIndex, selectedCourse->getCode());
    }
    if (selectedCourse->getEvaluationCount() == 0)
    {
        ui->choose->hide();
        ui->available->setText("No Evaluations Available");
    }
    else
    {
        ui->choose->show();
        ui->available->setText("Available Evaluations:");
        // list all evaluations (not calling listAvailable as it is a special case)
        vector<string> names = selectedCourse->listAllEvaluations();
        for (int i = 0; i < names.size(); i++)
        {
            ui->listWidget_items->addItem(QString::fromStdString(names[i]));
        }
    }
    ui->choose->setText(QString::fromStdString("Choose an Evaluation"));
    ui->groupBox_addItem->setTitle("Add an Evaluation");
    ui->groupBox_updateItem->setTitle("Update selected Evaluation");
    ui->groupBox_addItem->show();
    ui->groupBox_updateItem->show();
    ui->pushButtonEvaluations->hide();
}
// function to check whether a clo has been tested(in at least 2 questions)
bool MainWindow::checkCLOTested(Course *course, int cloID)
{
    int count = 0;
    // if no evaluations, then return false as no clo tested
    if (course->getEvaluationCount() == 0)
        return false;
    for (int i = 0; i < course->getEvaluationCount(); i++)
    {
        Evaluation *eval = course->getEvaluation(i);
        for (int j = 0; j < eval->getQuestionCount(); j++)
        {
            if (eval->getQuestion(j).getCLO() == cloID)
            {
                count++;
                if (count == 2)
                    return true;
            }
        }
    }
    return false;
}
// function to check whether all clos of a course have been tested
bool MainWindow::checkAllCLOsTested(Course *course)
{
    // if no evaluations, then return false as no clo tested
    if (course->getCount() == 0)
        return false;
    for (int i = 0; i < course->getCount(); i++)
    {
        if (!checkCLOTested(course, course->get(i)->getID()))
            return false;
    }
    return true;
}
// if checkTested is clicked, it will check for all clos tested or a single clo depending on current window and give information
void MainWindow::on_checkTested_clicked()
{
    QString current_window;
    current_window = ui->Heading_generic->text();
    if (ui->listWidget_items->currentItem() == NULL)
    {
        QMessageBox::warning(this, current_window + " Selection", "Select a " + current_window + " to check.");
        return;
    }
    if (current_window == "CLO")
    {
        CLO *clo = selectedCourse->get(ui->listWidget_items->currentRow());
        if (selectedCourse->getCount() == 0)
        {
            selectedCourse->initCLOs(selectedProgram->getName(), ploIndex, selectedCourse->getCode());
        }
        if (selectedCourse->getEvaluationCount() == 0)
            selectedCourse->initEvaluations(selectedProgram->getName(), ploIndex, selectedCourse->getCode());
        if (checkCLOTested(selectedCourse, clo->getID()))
        {
            QMessageBox::information(this, "CLO Tested", "CLO has been tested in at least 2 questions.");
        }
        else
        {
            QMessageBox::information(this, "CLO Not Tested", "CLO has not been tested in at least 2 questions.");
        }
    }
    else if (current_window == "Course")
    {
        Course *course = selectedPLO->get(ui->listWidget_items->currentRow());
        if (course->getCount() == 0)
        {
            course->initCLOs(selectedProgram->getName(), ploIndex, course->getCode());
        }
        if (course->getEvaluationCount() == 0)
            course->initEvaluations(selectedProgram->getName(), ploIndex, course->getCode());
        if (checkAllCLOsTested(course))
        {
            QMessageBox::information(this, "All CLOs Tested", "All CLOs have been tested in at least 2 questions.");
        }
        else
        {
            QMessageBox::information(this, "CLOs Not Tested", "All CLOs have not been tested in at least 2 questions.");
        }
    }
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->stackedWidget->setCurrentIndex(0);
    ui->comboBoxAddEval->show();
    ui->comboBoxUpdEval->show();
    //adding options to comboBox for evaluations
    //maximum 10 quizes and assignments
    for (int i = 1; i <= 10; i++)
    {
        ui->comboBoxAddEval->addItem("Quiz-" + QString::number(i));
        ui->comboBoxUpdEval->addItem("Quiz-" + QString::number(i));
    }
    for (int i = 1; i <= 10; i++)
    {
        ui->comboBoxAddEval->addItem("Assignment-" + QString::number(i));
        ui->comboBoxUpdEval->addItem("Assignment-" + QString::number(i));
    }
    ui->comboBoxAddEval->addItem("MidTerm-1");
    ui->comboBoxUpdEval->addItem("MidTerm-1");
    ui->comboBoxAddEval->addItem("MidTerm-2");
    ui->comboBoxUpdEval->addItem("MidTerm-2");
    ui->comboBoxAddEval->addItem("Project");
    ui->comboBoxUpdEval->addItem("Project");
    ui->comboBoxAddEval->addItem("Final");
    ui->comboBoxUpdEval->addItem("Final");
    //setting inital values of components
    ui->stackedWidget_add->setCurrentIndex(0);
    ui->stackedWidget_add_2->setCurrentIndex(0);
    ui->stackedWidget_update->setCurrentIndex(0);
    ui->stackedWidget_update_2->setCurrentIndex(0);
}

MainWindow::~MainWindow()
{
    delete ui;
}

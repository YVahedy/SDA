#include "course.h"
#include <QDir>
//basic constructor
Course::Course(string name, string code)
{
    this->name = name;
    this->code = code;
}
//getters and setters
CLO *Course::get(int num)
{
    return clos[num];
}
//function checks all existing CLO ids and returns the next id
int Course::getNewID()
{
    int id = 1;
    if (clos.size() > 0)
    {
        id = clos[clos.size() - 1]->getID() + 1;
    }
    return id;
}
string Course::getName()
{
    return name;
}
string Course::getCode()
{
    return code;
}
//update name and code of course
void Course::updateName(string name)
{
    this->name = name;
}
void Course::updateCode(string code)
{
    this->code = code;
}
//add a new CLO
void Course::add(string description)
{
    int id = getNewID();
    CLO *clo = new CLO(id, description);
    clos.push_back(clo);
}
//get all CLO descriptions for printing in GUI
vector<string> Course::listAll()
{
    vector<string> descriptions;
    for (int i = 0; i < clos.size(); i++)
    {
        descriptions.push_back(clos[i]->getDescription());
    }
    return descriptions;
}
//get the number of CLOs
int Course::getCount()
{
    return clos.size();
}
//save all CLOs to file
void Course::save(string pName, int ploNum, string courseCode)
{
    //create directories
    QDir dir;
    if (!dir.mkpath(QString::fromStdString(pName + "/" + to_string(ploNum) + "/" + courseCode)))
    {
        qDebug() << "Failed to create directories";
        return;
    }
    //save CLO id and description separated by a space
    ofstream file(pName + "/" + to_string(ploNum) + "/" + courseCode + "/clos.txt");
    for (int i = 0; i < clos.size(); i++)
    {
        file <<to_string(clos[i]->getID()) + " " + clos[i]->getDescription() + "\n";
    }
    file.close();
}
//initialize all CLOs from file
void Course::initCLOs(string pName, int ploNum, string courseCode)
{
    //create directories if they do not exist
    fs::create_directory(pName + "/" + to_string(ploNum) + "/" + courseCode);
    ifstream file(pName + "/" + to_string(ploNum) + "/" + courseCode + "/clos.txt");
    if (!file)
    {
        //create clos.txt file if it does not exist
        ofstream newFile(pName + "/" + to_string(ploNum) + "/" + courseCode + "/clos.txt");
        newFile.close();
        return;
    }
    string id;
    string cloDescription;
    //read id and description from file seperated by a space
    while (file >> id && getline(file, cloDescription))
    {
        CLO *clo = new CLO(stoi(id), cloDescription);
        clos.push_back(clo);
    }
}
//update a CLO description only in memory
void Course::update(int index,string description)
{
    clos[index]->setDescription(description);
}
//remove a CLO from memory
void Course::remove(int index)
{
    clos.erase(clos.begin()+index);
}
//add a new evaluation in memory
void Course::addEvaluation(string type)
{
    Evaluation *evaluation = new Evaluation(type);
    evaluations.push_back(evaluation);
}
//get an evaluation at a specific index in memory
Evaluation *Course::getEvaluation(int num)
{
    return evaluations[num];
}
//get the number of evaluations
int Course::getEvaluationCount()
{
    return evaluations.size();
}
//save all evaluations to file (this is done everytime changes made in memory are saved to file)
void Course::saveEvaluation(int num, string pName, int ploNum, string courseCode)
{
    //create directories
    QDir dir;
    if (!dir.mkpath(QString::fromStdString(pName + "/" + to_string(ploNum) + "/" + courseCode)))
    {
        qDebug() << "Failed to create directories";
        return;
    }
    //save evaluation type to file
    ofstream file(pName + "/" + to_string(ploNum) + "/" + courseCode + "/evaluations.txt");
    for (int i = 0; i < evaluations.size(); i++)
    {
        file << evaluations[i]->getType() + "\n";
    }
    file.close();
}
//initialize all evaluations and their questions
void Course::initEvaluations(string pName, int ploNum, string courseCode)
{
    //create directories if they do not exist
    fs::create_directory(pName + "/" + to_string(ploNum) + "/" + courseCode);
    ifstream file(pName + "/" + to_string(ploNum) + "/" + courseCode + "/evaluations.txt");
    if (!file)
    {
        ofstream newFile(pName + "/" + to_string(ploNum) + "/" + courseCode + "/evaluations.txt");
        newFile.close();
        return;
    }
    string type;
    //read evaluation types from file
    while (getline(file, type))
    {
        Evaluation *evaluation = new Evaluation(type);
        //initialize questions for each evaluation
        evaluation->initQuestions(pName, ploNum, courseCode, type);
        evaluations.push_back(evaluation);
    }
}
//update an evaluation type in memory
void Course::updateEvaluation(int num, string type)
{
    evaluations[num]->setType(type);
}
//remove an evaluation from memory
void Course::removeEvaluation(int num)
{
    evaluations.erase(evaluations.begin() + num);
}
//check if an evaluation of a specific type exists eg. there cannot be two quiz 1s
bool Course::checkEvaluationExists(string type)
{
    for (int i = 0; i < evaluations.size(); i++)
    {
        if (evaluations[i]->getType() == type)
        {
            return true;
        }
    }
    return false;
}
//get all evaluation types for printing in GUI
vector<string> Course::listAllEvaluations()
{
    vector<string> types;
    for (int i = 0; i < evaluations.size(); i++)
    {
        types.push_back(evaluations[i]->getType());
    }
    return types;
}

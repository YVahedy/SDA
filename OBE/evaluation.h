#ifndef EVALUATION_H
#define EVALUATION_H
#include <vector>
#include "question.h"
#include <fstream>
#include <filesystem>
#include <QDir>
using namespace std;
namespace fs = std::filesystem;
class Evaluation
{
private:
    string type;
    vector<Question> questions;

public:
    Evaluation(string type);
    void addQuestion(string text,int cloID);
    string getType();
    void setType(string type);
    vector<Question> listAllQuestions();
    void removeQuestion(int num);
    void updateQuestion(int num, string text, int cloID);
    Question getQuestion(int num);
    int getQuestionCount();
    void saveQuestions(string pName, int ploNum, string courseCode, string evaluationType);
    void initQuestions(string pName, int ploNum, string courseCode, string evaluationType);

};

#endif // EVALUATION_H

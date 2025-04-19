#include "evaluation.h"
//basic constructo
Evaluation::Evaluation(string type)
{
    this->type = type;
}
//add question to evaluation
void Evaluation::addQuestion(string text,int cloID)
{
    Question question;
    question.setText(text);
    question.setCLO(cloID);//id of the clo tested
    questions.push_back(question);
}\
//getters and setters
string Evaluation::getType()
{
    return type;
}
void Evaluation::setType(string type)
{
    this->type = type;
}
//get all questions
vector<Question> Evaluation::listAllQuestions()
{
    return questions;
}
//remove question
void Evaluation::removeQuestion(int num)
{
    questions.erase(questions.begin() + num);
}
//update question
void Evaluation::updateQuestion(int num, string text, int cloID)
{
    questions[num].setText(text);
    questions[num].setCLO(cloID);
}
//get question by number
Question Evaluation::getQuestion(int num)
{
    return questions[num];
}
//get number of questions
int Evaluation::getQuestionCount()
{
    return questions.size();
}
//save questions to file
void Evaluation::saveQuestions(string pName, int ploNum, string courseCode, string evaluationType)
{
    //create directories
    QDir dir;
    if (!dir.mkpath(QString::fromStdString(pName + "/" + to_string(ploNum) + "/" + courseCode + "/" + evaluationType)))
    {
        qDebug() << "Failed to create directories";
        return;
    }
    //save questions to file
    ofstream file(pName + "/" + to_string(ploNum) + "/" + courseCode + "/" + evaluationType + "/questions.txt");
    //save cloid and question text seperated by a space
    for (int i = 0; i < questions.size(); i++)
    {
        file << questions[i].getCLO() << " " << questions[i].getText() + "\n";
    }
    file.close();
}
//initialize questions from file
void Evaluation::initQuestions(string pName, int ploNum, string courseCode, string evaluationType)
{
    //create directories if they do not exist
    fs::create_directory(pName + "/" + to_string(ploNum) + "/" + courseCode + "/" + evaluationType);
    ifstream file(pName + "/" + to_string(ploNum) + "/" + courseCode + "/" + evaluationType + "/questions.txt");
    if (!file)
    {
        //create file if it does not exist
        ofstream newFile(pName + "/" + to_string(ploNum) + "/" + courseCode + "/" + evaluationType + "/questions.txt");
        newFile.close();
        return;
    }
    int cloID;
    string text;
    //read cloid and question text from file separated by space
    while (file >> cloID && getline(file, text))
    {
        Question question;
        question.setText(text);
        question.setCLO(cloID);
        questions.push_back(question);
    }
}



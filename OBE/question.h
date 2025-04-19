#ifndef QUESTION_H
#define QUESTION_H
#include "clo.h"
#include <string>
#include <vector>
using namespace std;
class Question
{
private:
    string text;
    int cloID;
public:
    Question();
    void setText(string text);
    void setCLO(int cloID);
    int getCLO();
    string getText();
};

#endif // QUESTION_H

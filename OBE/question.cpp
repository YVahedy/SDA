#include "question.h"

Question::Question() {}
//setters and getters
void Question::setText(string text)
{
    this->text = text;
}
string Question::getText()
{
    return text;
}
void Question::setCLO(int cloID)
{
    this->cloID = cloID;
}
int Question::getCLO()
{
    return cloID;
}
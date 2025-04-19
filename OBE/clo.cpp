#include "clo.h"
#include <QDir>
//basic constructor
CLO::CLO(int id,string description)
{
    this->id = id;
    this->description = description;
}
//getters and setters
int CLO::getID()
{
    return id;
}
string CLO::getDescription()
{
    return description;
}
void CLO::setDescription(string description)
{
    this->description = description;
}
//function to add topics in 'topicsCovered' vector
void CLO::add(string topic)
{
    topicCovered.push_back(topic);
}
//function to get all topics in 'topicsCovered' vector
vector<string> CLO::listAll()
{
    return topicCovered;
}
//function to initialize topics from file
void CLO::initTopics(string pName, int ploNum, string courseCode, int cloNum)
{
    //check if file exists
    ifstream file(pName + "/" + to_string(ploNum) + "/" + courseCode + "/" + to_string(cloNum) + "/topics.txt");
    if (!file)
    {
        //create file if it does not exist
        ofstream newFile(pName + "/" + to_string(ploNum) + "/" + courseCode + "/" + to_string(cloNum) + "/topics.txt");
        newFile.close();
        return;
    }
    string topic;
    //read topics from file, once per line
    while (getline(file, topic))
    {
        topicCovered.push_back(topic);
    }
    file.close();
}
//function to save topics to file
void CLO::save(string pName, int ploNum, string courseCode, int cloNum)
{
    //create directories
    QDir dir;
    if (!dir.mkpath(QString::fromStdString(pName + "/" + to_string(ploNum) + "/" + courseCode + "/" + to_string(cloNum))))
    {
        qDebug() << "Failed to create directories";
        return;
    }
    //save topics to file one per line
    ofstream file(pName + "/" + to_string(ploNum) + "/" + courseCode + "/" + to_string(cloNum) + "/topics.txt");
    for (int i = 0; i < topicCovered.size(); i++)
    {
        file << topicCovered[i] << endl;
    }
    file.close();
}
//get count of topics
int CLO::getCount()
{
    return topicCovered.size();
}
//remove topic at index 'num'
void CLO::remove(int num)
{
    topicCovered.erase(topicCovered.begin() + num);
}
//update topic at index 'num' with 'value'
void CLO::update(int num, string value)
{
    topicCovered[num] = value;
}

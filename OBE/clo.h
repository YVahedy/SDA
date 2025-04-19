#ifndef CLO_H
#define CLO_H

#include <string>
#include <vector>
#include <fstream>
#include <filesystem>
using namespace std;
class CLO
{
private:
    int id;
    string description;
    vector<string> topicCovered;

public:
    CLO(int id,string description);
    int getID();
    string getDescription();
    void setDescription(string description);
    void add(string topic);
    vector<string> listAll();
    void initTopics(string pName, int ploNum, string courseCode, int cloNum);
    void save(string pName, int ploNum, string courseCode, int cloNum);
    int getCount();
    void remove(int num);
    void update(int num, string value);
};

#endif // CLO_H

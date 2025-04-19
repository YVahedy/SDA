#ifndef PLO_H
#define PLO_H
#include "course.h"
class PLO
{
private:
    int id;
    string description;
    vector<Course *> courses;

public:
    PLO(int id, string description);
    int getID();
    string getDescription();
    void setDescription(string description);
    void add(string code,string name);
    void update(int num, string value,string cname);
    vector<string> listAll();
    void save(string pName, int ploNum, string dummy);
    void initCourses(string pName, int ploNum);
    Course *get(int num);
    int getCount();
    void remove(int num);
};

#endif // PLO_H

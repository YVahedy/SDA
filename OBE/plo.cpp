#include "plo.h"
//basic constructor
PLO::PLO(int id,string description)
{
    this->id = id;
    this->description = description;
}
//getters and setters
int PLO::getID()
{
    return id;
}
string PLO::getDescription()
{
    return description;
}
void PLO::setDescription(string description)
{
    this->description = description;
}
//add a new course
void PLO::add(string code, string name)
{
    Course *course = new Course(name, code);
    courses.push_back(course);
}
//get all course names and codes in single string to display in GUI
vector<string> PLO::listAll()
{
    vector<string> coursesInfo;
    for (int i = 0; i < courses.size(); i++)
    {
        coursesInfo.push_back(courses[i]->getCode() + ": " + courses[i]->getName());
    }
    return coursesInfo;
}
//save courses to file
void PLO::save(string pName, int ploNum, string dummy)
{
    ofstream file(pName + "/" + to_string(ploNum) + "/courses.txt");
    for (int i = 0; i < courses.size(); i++)
    {
        file << courses[i]->getCode() << " " << courses[i]->getName() << endl;
    }
    file.close();
}
//initialize courses from file
void PLO::initCourses(string pName, int ploNum)
{
    fs::create_directory(pName + "/" + to_string(ploNum));
    ifstream file(pName + "/" + to_string(ploNum) + "/courses.txt");
    if (!file)
    {
        ofstream newFile(pName + "/" + to_string(ploNum) + "/courses.txt");
        newFile.close();
        return;
    }
    string courseName;
    string courseCode;
    while (file >> courseCode && getline(file, courseName))
    {
        Course *course = new Course(courseName, courseCode);
        courses.push_back(course);
    }
    file.close();
}
//get course by number
Course *PLO::get(int num)
{
    return courses[num];
}
//get number of courses
int PLO::getCount()
{
    return courses.size();
}
//update course name and code
void PLO::update(int index,string cname,string value)
{
    courses[index]->updateName(value);
    courses[index]->updateCode(cname);
}
//remove course at index 'num'
void PLO::remove(int num)
{
    courses.erase(courses.begin() + num);
}

#include "obe.h"
//basic constructor
void OBE::initPrograms()
{
    ifstream file("progs.txt");
    if (!file)
    {
        ofstream newFile("progs.txt");
        newFile.close();
        return;
    }

    string programName;
    while (getline(file, programName))
    {
        Program program(programName);
        programs.push_back(program);
    }

    file.close();
}
//save all programs to file
//generic function listAvailable will call save function so dummy parameters are added to match the function signature
void OBE::save(string dummy1, int dummy2, string dummy3)
{
    ofstream file("progs.txt");
    for (int i = 0; i < programs.size(); i++)
    {
        file << programs[i].getName() << endl;
    }
    file.close();
}
//add a program
void OBE::add(string name)
{
    Program program(name);
    programs.push_back(program);
}
//get all program names
vector<string> OBE::listAll()
{
    vector<string> names;
    for (int i = 0; i < programs.size(); i++)
    {
        names.push_back(programs[i].getName());
    }
    return names;
}
Program *OBE::get(int num)
{
    return &programs[num];
}
//get number of programs
int OBE::getCount()
{
    return programs.size();
}
//update program name
void OBE::update(int num, string name)
{
    programs[num].updateName(name);
}
//remove program at index 'num'
void OBE::remove(int num)
{
    programs.erase(programs.begin() + num);
}
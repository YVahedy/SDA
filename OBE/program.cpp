#include "program.h"
#include <cstddef>
//basic constructor
Program::Program(string name)
{
    this->name = name;
}
//getters and setters
string Program::getName()
{
    return name;
}
//function checks all existing PLO ids and returns the next id just like for clos in course.cpp
int Program::getNewID()
{
    int newID = 1;
    if(plos.size() > 0)
    {
        newID = (plos[plos.size() - 1]->getID())+1;
    }
    return newID;
}
//update name of program
void Program::updateName(string name)
{
    this->name = name;
}
//add a new PLO
void Program::add(string description)
{
    int id=getNewID();
    PLO *plo = new PLO(id,description);
    plos.push_back(plo);
}
//initialize PLOs from file
void Program::initPLOs()
{
    // create directory /"name" if it does not exist
    fs::create_directory(name);
    ifstream file(name + "/plos.txt");
    if (!file)
    {
        ofstream newFile(name + "/plos.txt");
        newFile.close();
        return;
    }
    string ploID;
    string ploDescription;
    while (file >> ploID && getline(file, ploDescription))
    {
        PLO *plo = new PLO(stoi(ploID), ploDescription);
        plos.push_back(plo);
    }
}
//save PLOs to file
void Program::save(string dummy1, int dummy2, string dummy3)
{
    ofstream file(name + "/plos.txt");
    for (int i = 0; i < plos.size(); i++)
    {
        file <<to_string(plos[i]->getID())+" "+plos[i]->getDescription()+"\n";
    }
    file.close();
}
//get all PLO descriptions for printing in GUI
vector<string> Program::listAll()
{
    vector<string> descriptions;
    for (int i = 0; i < plos.size(); i++)
    {
        descriptions.push_back(plos[i]->getDescription());
    }
    return descriptions;
}
//get a PLO by its index
PLO *Program::get(int num)
{
    return plos[num];
}
//get number of PLOs
int Program::getCount()
{
    return plos.size();
}
//update PLO description
void Program::update(int num, string description)
{
    plos[num]->setDescription(description);
}
//remove PLO at index 'num'
void Program::remove(int num)
{
    plos.erase(plos.begin() + num);
}
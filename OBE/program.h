#ifndef PROGRAM_H
#define PROGRAM_H
#include "plo.h"
class Program
{
private:
    string name;
    vector<PLO *> plos;

public:
    Program() {}
    Program(string name);
    int getNewID();
    string getName();
    void updateName(string name);
    void add(string description);
    void initPLOs();
    void save(string dummy1, int dummy2, string dummy3);
    vector<string> listAll();
    PLO *get(int num);
    int getCount();
    void update(int num, string description);
    void remove(int num);
};

#endif // PROGRAM_H

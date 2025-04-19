#ifndef OBE_H
#define OBE_H
#include "program.h"
class OBE
{
private:
    vector<Program> programs;

public:
    void initPrograms();
    void save(string dummy1, int dummy2, string dummy3);
    void add(string name);
    void update(int num, string name);
    vector<string> listAll();
    Program *get(int num);
    int getCount();
    void remove(int num);
};

#endif // OBE_H

#ifndef COURSE_H
#define COURSE_H
#include "clo.h"
#include "evaluation.h"
#include <fstream>
#include <filesystem>
namespace fs = std::filesystem;

class Course
{
private:
    string name;
    string code;
    vector<CLO *> clos;
    vector<Evaluation *> evaluations;

public:
    Course(string name, string code);
    string getName();
    string getCode();
    void updateName(string name);
    void updateCode(string code);
    void add(string description);
    vector<string> listAll();
    CLO *get(int num);
    int getNewID();
    int getCount();
    void save(string pName, int ploNum, string courseCode);
    void initCLOs(string pName, int ploNum, string courseCode);
    void update(int num, string description);
    void remove(int num);
    void addEvaluation(string type);
    Evaluation *getEvaluation(int num);
    int getEvaluationCount();
    void saveEvaluation(int num, string pName, int ploNum, string courseCode);
    void initEvaluations(string pName, int ploNum, string courseCode);
    void updateEvaluation(int num, string type);
    void removeEvaluation(int num);
    bool checkEvaluationExists(string type);
    vector<string> listAllEvaluations();
};

#endif // COURSE_H

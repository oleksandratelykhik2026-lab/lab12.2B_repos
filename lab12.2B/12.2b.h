#pragma once
#include <string>
using namespace std;

enum Specialty
{
    ComputerScience,
    Informatics,
    MathematicsEconomics,
    PhysicsInformatics,
    LaborEducation
};

union ThirdGrade
{
    int programming;
    int numericalMethods;
    int pedagogy;
};

struct Student
{
    char surname[30];
    int course;
    Specialty specialty;
    int physics;
    int mathematics;
    ThirdGrade thirdGrade;
};

bool CreateFile(const string& filename, int count);
bool PrintFile(const string& filename);

bool CountProgrammingGrades(
    const string& filename,
    int& count5,
    int& count4,
    int& count3
);

bool CalculatePercentage(
    const string& filename,
    double& percentage
);

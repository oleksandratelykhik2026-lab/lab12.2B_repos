#include "12.2b.h"
#include <iostream>
#include <fstream>
#include <iomanip>

using namespace std;

bool CreateFile(const string& filename, int count)
{
    ofstream file(filename, ios::binary);

    if (!file)
        return false;

    Student student;

    for (int i = 0; i < count; i++)
    {
        cout << "\nStudent" << i + 1 << endl;

        cout << "Last Name: ";
        cin >> student.surname;

        cout << "Course: ";
        cin >> student.course;

        cout << "Specialty:\n";
        cout << "0 - Computer Science\n";
        cout << "1 - Informatics\n";
        cout << "2 - Mathematics and Economics\n";
        cout << "3 - Physics and Informatics\n";
        cout << "4 - Vocational Training\n";

        int choice;
        cout << "Your choice: ";
        cin >> choice;

        if (choice < 0 || choice > 4)
        {
            cout << "Invalid specialty number!\n";
            return false;
        }

        student.specialty = static_cast<Specialty>(choice);

        cout << "Grade in Physics: ";
        cin >> student.physics;

        cout << "Grade in Mathematics: ";
        cin >> student.mathematics; 

        switch (student.specialty)
        {
        case ComputerScience:
            cout << "Grade in Programming: ";
            cin >> student.thirdGrade.programming;
            break;

        case Informatics:
            cout << "Grade in Numerical Methods: ";
            cin >> student.thirdGrade.numericalMethods;
            break;

        default:
            cout << "Grade in Pedagogy: ";
            cin >> student.thirdGrade.pedagogy;
            break;
        }

        file.write(reinterpret_cast<char*>(&student), sizeof(Student));
    }

    file.close();
    return true;
}

bool PrintFile(const string& filename)
{
    ifstream file(filename, ios::binary);

    if (!file)
        return false;

    Student student;
    int number = 1;

    cout << "\nSTUDENT LIST\n";

    cout << left
        << setw(5) << "№"
        << setw(15) << "Last Name"
        << setw(7) << "Course"
        << setw(25) << "Specialty"
        << setw(10) << "Physics"
        << setw(12) << "Mathematics"
        << setw(12) << "Programming"
        << setw(12) << "Numerical Methods"
        << setw(12) << "Pedagogy"
        << endl;

    while (file.read(reinterpret_cast<char*>(&student), sizeof(Student)))
    {
        cout << left
            << setw(5) << number++
            << setw(15) << student.surname
            << setw(7) << student.course;

        switch (student.specialty)
        {
        case ComputerScience:
            cout << setw(25) << "Computer Science";
            break;

        case Informatics:
            cout << setw(25) << "Informatics";
            break;

        case MathematicsEconomics:
            cout << setw(25) << "Mathematics and Economics";
            break;

        case PhysicsInformatics:
            cout << setw(25) << "Physics and Informatics";
            break;

        case LaborEducation:
            cout << setw(25) << "Labor Education";
            break;
        }

        cout << setw(10) << student.physics
            << setw(12) << student.mathematics;

        if (student.specialty == ComputerScience)
        {
            cout << setw(12) << student.thirdGrade.programming
                << setw(12) << "-"
                << setw(12) << "-";
        }
        else if (student.specialty == Informatics)
        {
            cout << setw(12) << "-"
                << setw(12) << student.thirdGrade.numericalMethods
                << setw(12) << "-";
        }
        else
        {
            cout << setw(12) << "-"
                << setw(12) << "-"
                << setw(12) << student.thirdGrade.pedagogy;
        }

        cout << endl;
    }

    file.close();
    return true;
}
bool CountProgrammingGrades(
    const string& filename,
    int& count5,
    int& count4,
    int& count3
)
{
    ifstream file(filename, ios::binary);

    if (!file)
        return false;

    count5 = 0;
    count4 = 0;
    count3 = 0;

    Student student;

    while (file.read(reinterpret_cast<char*>(&student), sizeof(Student)))
    {
        if (student.specialty == ComputerScience)
        {
            if (student.thirdGrade.programming == 5)
                count5++;
            else if (student.thirdGrade.programming == 4)
                count4++;
            else if (student.thirdGrade.programming == 3)
                count3++;
        }
    }

    file.close();
    return true;
}
bool CalculatePercentage(
    const string& filename,
    double& percentage
)
{
    ifstream file(filename, ios::binary);

    if (!file)
        return false;

    Student student;
    int total = 0;
    int successful = 0;

    while (file.read(reinterpret_cast<char*>(&student), sizeof(Student)))
    {
        total++;

        if ((student.physics == 4 || student.physics == 5) &&
            (student.mathematics == 4 || student.mathematics == 5))
        {
            successful++;
        }
    }

    file.close();

    if (total == 0)
        return false;

    percentage = successful * 100.0 / total;

    return true;
}

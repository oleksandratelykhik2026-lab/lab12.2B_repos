#include "12.2b.h"
#include <iostream>
#include <iomanip>

using namespace std;

int main()
{
    string filename;
    int count;

    cout << "Enter the name of the file: ";
    cin >> filename;

    cout << "Enter the number of students: ";
    cin >> count;

    if (count <= 0)
    {
        cout << "The number of students must be positive!\n";
        return 1;
    }

    if (!CreateFile(filename, count))
    {
        cout << "File creation error!\n";
        return 1;
    }

    cout << "\nData has been written to the file successfully.\n";

    if (!PrintFile(filename))
    {
        cout << "File reading error!\n";
        return 1;
    }

    int count5, count4, count3;

    if (!CountProgrammingGrades(filename, count5, count4, count3))
    {
        cout << "Grades counting error!\n";
        return 1;
    }

    cout << "\nGrades in Programming:\n";
    cout << "Grade 5: " << count5 << endl;
    cout << "Grade 4: " << count4 << endl;
    cout << "Grade 3: " << count3 << endl;

    double percentage;

    if (!CalculatePercentage(filename, percentage))
    {
        cout << "Percentage calculation error!\n";
        return 1;
    }

    cout << fixed << setprecision(2);
    cout << "\nPercentage of students who received 4 or 5 "
        << "in physics and mathematics: "
        << percentage << "%\n";

    return 0;
}
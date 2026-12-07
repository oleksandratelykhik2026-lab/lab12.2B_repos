#include "pch.h"
#include "CppUnitTest.h"
#include "../lab12.2B/12.2b.h"
#include "../lab12.2B/functions.cpp"
#include "../lab12.2B/lab12.2B.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest122В
{
    TEST_CLASS(UnitTest122В)
    {
    public:

        TEST_METHOD(TestMethod1)
        {
        
                const string filename = "test12_2.bin";

                Student s1 = {};
                strcpy_s(s1.surname, "I");
                s1.specialty = ComputerScience;
                s1.thirdGrade.programming = 5;

                Student s2 = {};
                strcpy_s(s2.surname, "P");
                s2.specialty = ComputerScience;
                s2.thirdGrade.programming = 4;

                Student s3 = {};
                strcpy_s(s3.surname, "S");
                s3.specialty = ComputerScience;
                s3.thirdGrade.programming = 3;

                Student s4 = {};
                strcpy_s(s4.surname, "K");
                s4.specialty = Informatics;
                s4.thirdGrade.numericalMethods = 5;

                ofstream file(filename, ios::binary);
                file.write(reinterpret_cast<char*>(&s1), sizeof(Student));
                file.write(reinterpret_cast<char*>(&s2), sizeof(Student));
                file.write(reinterpret_cast<char*>(&s3), sizeof(Student));
                file.write(reinterpret_cast<char*>(&s4), sizeof(Student));
                file.close();

                int count5, count4, count3;

                bool result = CountProgrammingGrades(
                    filename, count5, count4, count3
                );

                Assert::IsTrue(result);
                Assert::AreEqual(1, count5);
                Assert::AreEqual(1, count4);
                Assert::AreEqual(1, count3);
        }

            TEST_METHOD(TestCalculatePercentage)
            {
                const string filename = "test12_2.bin";

                Student s1 = {};
                s1.physics = 5;
                s1.mathematics = 4;

                Student s2 = {};
                s2.physics = 4;
                s2.mathematics = 5;

                Student s3 = {};
                s3.physics = 3;
                s3.mathematics = 5;

                Student s4 = {};
                s4.physics = 5;
                s4.mathematics = 3;

                ofstream file(filename, ios::binary);
                file.write(reinterpret_cast<char*>(&s1), sizeof(Student));
                file.write(reinterpret_cast<char*>(&s2), sizeof(Student));
                file.write(reinterpret_cast<char*>(&s3), sizeof(Student));
                file.write(reinterpret_cast<char*>(&s4), sizeof(Student));
                file.close();

                double percentage = 0;

                bool result = CalculatePercentage(filename, percentage);

                Assert::IsTrue(result);
                Assert::AreEqual(50.0, percentage, 0.01);
            }
        };
    };
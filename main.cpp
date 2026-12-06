
#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>
using namespace std;

struct Subject
{
    string subjectName;
    int marks;
};

class Student
{
private:
    int rollNumber;
    string studentName;
    Subject subjects[5];
    int rank = 0;

public:
    void setRollNumber(int roll)
    {
        rollNumber = roll;
    }

    void setName(string name)
    {
        studentName = name;
    }

    void setSubject(int index, string subject, int marks)
    {
        subjects[index].subjectName = subject;
        subjects[index].marks = marks;
    }

    void setRank(int r)
    {
        rank = r;
    }

    int getRank()
    {
        return rank;
    }

    int calculateTotal()
    {
        int total = 0;

        for (int i = 0; i < 5; i++)
        {
            total += subjects[i].marks;
        }

        return total;
    }

    double calculatePercentage()
    {
        return (calculateTotal() / 500.0) * 100;
    }

    string calculateGrade()
    {
        double percentage = calculatePercentage();

        if (percentage >= 90)
            return "A+";
        else if (percentage >= 80)
            return "A";
        else if (percentage >= 70)
            return "B";
        else if (percentage >= 60)
            return "C";
        else if (percentage >= 40)
            return "D";
        else
            return "Fail";
    }

    string calculateDivision()
    {
        double percentage = calculatePercentage();

        if (percentage >= 60)
            return "First Division";
        else if (percentage >= 45)
            return "Second Division";
        else if (percentage >= 33)
            return "Third Division";
        else
            return "Fail";
    }

    void display(ostream &out)
    {
        out << "\n========== REPORT CARD ==========\n";

        out << "Roll Number: " << rollNumber << endl;
        out << "Student Name: " << studentName << endl;

        out << "\nSubject Details:\n";

        for (int i = 0; i < 5; i++)
        {
            out << subjects[i].subjectName << ": "
                << subjects[i].marks << endl;
        }

        out << "\nTotal Marks: " << calculateTotal() << "/500" << endl;

        out << fixed << setprecision(2);
        out << "Percentage: " << calculatePercentage() << "%" << endl;

        out << "Grade: " << calculateGrade() << endl;
        out << "Division: " << calculateDivision() << endl;
        out << "Rank: " << rank << endl;

        out << "=================================\n";
    }

    void display()
    {
        display(cout);
    }

    void display(int roll)
    {
        if (rollNumber == roll)
        {
            display();
        }
    }

    void display(string name)
    {
        if (studentName == name)
        {
            display();
        }
    }
};

int main()
{
    Student students[10];

    int n;

    do
    {
        cout << "Enter number of students (1-10): ";
        cin >> n;

        if (n < 1 || n > 10)
        {
            cout << "Invalid number! Please enter between 1 and 10.\n";
        }

    } while (n < 1 || n > 10);

    for (int i = 0; i < n; i++)
    {
        int roll;
        string name;

        cout << "\nEnter details of student " << i + 1 << endl;

        cout << "Enter roll number: ";
        cin >> roll;

        cin.ignore();

        cout << "Enter student name: ";
        getline(cin, name);

        students[i].setRollNumber(roll);
        students[i].setName(name);

        for (int j = 0; j < 5; j++)
        {
            string subject;
            int marks;

            cout << "\nEnter subject name: ";
            cin >> subject;

            do
            {
                cout << "Enter marks (0-100): ";
                cin >> marks;

                if (marks < 0 || marks > 100)
                {
                    cout << "Invalid marks! Enter marks between 0 and 100.\n";
                }

            } while (marks < 0 || marks > 100);

            students[i].setSubject(j, subject, marks);
        }
    }

    for (int i = 0; i < n; i++)
    {
        int currentRank = 1;

        for (int j = 0; j < n; j++)
        {
            if (students[j].calculateTotal() >
                students[i].calculateTotal())
            {
                currentRank++;
            }
        }

        students[i].setRank(currentRank);
    }

    int classTotal = 0;

    for (int i = 0; i < n; i++)
    {
        classTotal += students[i].calculateTotal();
    }

    double classAverage = (classTotal / (double)n);
    double classPercentage = (classAverage / 500.0) * 100;

    cout << "\n\n========== ALL STUDENT REPORT CARDS ==========\n";

    for (int i = 0; i < n; i++)
    {
        students[i].display();
    }

    cout << "\n========== CLASS SUMMARY ==========\n";

    cout << "Total Students: " << n << endl;
    cout << "Class Average Marks: " << fixed << setprecision(2)
         << classAverage << "/500" << endl;
    cout << "Class Average Percentage: "
         << classPercentage << "%" << endl;

    ofstream reportFile("reportcards.txt");

    if (reportFile.is_open())
    {
        reportFile << "SCHOOL REPORT CARD GENERATOR\n";

        for (int i = 0; i < n; i++)
        {
            students[i].display(reportFile);
        }

        reportFile << "\n========== CLASS SUMMARY ==========\n";
        reportFile << "Total Students: " << n << endl;

        reportFile << fixed << setprecision(2);

        reportFile << "Class Average Marks: "
                   << classAverage << "/500" << endl;

        reportFile << "Class Average Percentage: "
                   << classPercentage << "%" << endl;

        reportFile.close();

        cout << "\nReport cards successfully saved in reportcards.txt\n";
    }
    else
    {
        cout << "\nError: Unable to create reportcards.txt\n";
    }

    return 0;
}

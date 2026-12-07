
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

    void setStudent(int roll, string name)
    {
        rollNumber = roll;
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

    int getRollNumber()
    {
        return rollNumber;
    }

    string getName()
    {
        return studentName;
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

void calculateRanks(Student students[], int n)
{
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
}

bool rollExists(Student students[], int n, int roll)
{
    for (int i = 0; i < n; i++)
    {
        if (students[i].getRollNumber() == roll)
        {
            return true;
        }
    }

    return false;
}

void addStudent(Student students[], int &n)
{
    if (n >= 10)
    {
        cout << "\nStudent limit reached!\n";
        return;
    }

    int roll;
    string name;

    cout << "\nEnter Roll Number: ";
    cin >> roll;

    if (rollExists(students, n, roll))
    {
        cout << "\nRoll Number already exists!\n";
        return;
    }

    cin.ignore();

    cout << "Enter Student Name: ";
    getline(cin, name);

    students[n].setStudent(roll, name);

    for (int i = 0; i < 5; i++)
    {
        string subject;
        int marks;

        cout << "\nEnter Subject Name: ";
        getline(cin, subject);

        do
        {
            cout << "Enter Marks (0-100): ";
            cin >> marks;

            if (marks < 0 || marks > 100)
            {
                cout << "Invalid marks! Try again.\n";
            }

        } while (marks < 0 || marks > 100);

        cin.ignore();

        students[n].setSubject(i, subject, marks);
    }

    n++;

    calculateRanks(students, n);

    cout << "\nStudent Added Successfully!\n";
}

void displayStudents(Student students[], int n)
{
    if (n == 0)
    {
        cout << "\nNo student records available!\n";
        return;
    }

    calculateRanks(students, n);

    for (int i = 0; i < n; i++)
    {
        students[i].display();
    }
}

void searchByRoll(Student students[], int n)
{
    int roll;

    cout << "\nEnter Roll Number to Search: ";
    cin >> roll;

    for (int i = 0; i < n; i++)
    {
        if (students[i].getRollNumber() == roll)
        {
            students[i].display(roll);
            return;
        }
    }

    cout << "\nStudent Not Found!\n";
}

void searchByName(Student students[], int n)
{
    string name;

    cin.ignore();

    cout << "\nEnter Student Name to Search: ";
    getline(cin, name);

    bool found = false;

    for (int i = 0; i < n; i++)
    {
        if (students[i].getName() == name)
        {
            students[i].display(name);
            found = true;
        }
    }

    if (!found)
    {
        cout << "\nStudent Not Found!\n";
    }
}

void saveStudents(Student students[], int n)
{
    ofstream file("reportcards.txt");

    if (!file.is_open())
    {
        cout << "\nUnable to open file!\n";
        return;
    }

    calculateRanks(students, n);

    file << "SCHOOL REPORT CARD GENERATOR\n";

    for (int i = 0; i < n; i++)
    {
        students[i].display(file);
    }

    file.close();

    cout << "\nStudent Records Saved Successfully!\n";
}

void deleteStudent(Student students[], int &n)
{
    if (n == 0)
    {
        cout << "\nNo student records available!\n";
        return;
    }

    int roll;

    cout << "\nEnter Roll Number to Delete: ";
    cin >> roll;

    for (int i = 0; i < n; i++)
    {
        if (students[i].getRollNumber() == roll)
        {
            for (int j = i; j < n - 1; j++)
            {
                students[j] = students[j + 1];
            }

            n--;

            calculateRanks(students, n);

            cout << "\nStudent Deleted Successfully!\n";
            return;
        }
    }

    cout << "\nStudent Not Found!\n";
}

int main()
{
    Student students[10];

    int n = 0;
    int choice;

    do
    {
        cout << "\n========== SCHOOL REPORT CARD GENERATOR ==========\n";

        cout << "1. Add Student\n";
        cout << "2. Display All Students\n";
        cout << "3. Search Student by Roll Number\n";
        cout << "4. Search Student by Name\n";
        cout << "5. Save Students in File\n";
        cout << "6. Delete Student\n";
        cout << "7. Exit\n";

        cout << "\nEnter Your Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            addStudent(students, n);
            break;

        case 2:
            displayStudents(students, n);
            break;

        case 3:
            if (n == 0)
                cout << "\nNo student records available!\n";
            else
                searchByRoll(students, n);
            break;

        case 4:
            if (n == 0)
                cout << "\nNo student records available!\n";
            else
                searchByName(students, n);
            break;

        case 5:
            saveStudents(students, n);
            break;

        case 6:
            deleteStudent(students, n);
            break;

        case 7:
            cout << "\nThank You for Using School Report Card Generator!\n";
            break;

        default:
            cout << "\nInvalid Choice! Please Try Again.\n";
        }

    } while (choice != 7);

    return 0;
}

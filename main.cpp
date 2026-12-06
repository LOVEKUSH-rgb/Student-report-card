#include <iostream>
#include <string>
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
    void display()
    {
        cout << "Roll Number: " << rollNumber << endl;
        cout << "Student Name: " << studentName << endl;

        for (int i = 0; i < 5; i++)
        {
            cout << subjects[i].subjectName << ": ";
            cout << subjects[i].marks << endl;
        }

        cout << "Total Marks: " << calculateTotal() << endl;
        cout << "Percentage: " << calculatePercentage() << "%" << endl;
        cout << "Grade: " << calculateGrade() << endl;
        cout << "Division: " << calculateDivision() << endl;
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
};
int main()
{
    Student students[10];
    students[0].setRollNumber(101);
    students[0].setName("Rahul");

    students[0].setSubject(0, "maths", 85);
    students[0].setSubject(1, "english", 90);
    students[0].display();

    return 0;
}
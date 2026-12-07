<div align="center">

# 🎓 School Report Card Generator

### A Menu-Driven C++ Student Report Card Management System

A console-based C++ project for adding student records, calculating academic results, searching students, generating report cards, and saving records to a file.

![C++](https://img.shields.io/badge/Language-C%2B%2B-00599C?style=for-the-badge&logo=cplusplus)
![OOP](https://img.shields.io/badge/Concept-Object%20Oriented%20Programming-6A5ACD?style=for-the-badge)
![Project](https://img.shields.io/badge/Project-P147-orange?style=for-the-badge)

</div>

---

## 🚀 Project at a Glance

| Project detail | Description |
|---|---|
| Project name | School Report Card Generator |
| Project ID | P147 |
| Programming language | C++ |
| Application style | Menu-driven, console-based |
| Maximum students | 10 |
| Subjects per student | 5 |
| Report file | `reportcards.txt` |

The application keeps student records in an array of `Student` objects while it is running. Users can add, display, search, delete, and save student report cards through a repeating menu.

## ✨ Main Features

| Feature | What it does |
|---|---|
| ➕ Add student | Records roll number, name, five subjects, and marks |
| 📋 Display students | Displays every student’s report card |
| 🔎 Search by roll number | Finds and displays a student using their roll number |
| 🔎 Search by name | Finds matching student name(s) |
| 💾 Save to file | Writes all current report cards to `reportcards.txt` |
| 🗑️ Delete student | Removes a student using their roll number |
| 🚪 Exit | Ends the menu loop |

## 🧭 Application Workflow

```mermaid
flowchart TD
    A([Start]) --> B[Show Main Menu]
    B --> C{Choose an Option}
    C -->|1| D[Add Student]
    C -->|2| E[Display All Students]
    C -->|3| F[Search by Roll Number]
    C -->|4| G[Search by Name]
    C -->|5| H[Save Records to File]
    C -->|6| I[Delete Student]
    C -->|7| J([Exit])
    D --> B
    E --> B
    F --> B
    G --> B
    H --> B
    I --> B
```

The `do-while` loop keeps showing the menu until the user selects **7. Exit**. A `switch` statement routes the selected menu option to the corresponding operation.

## 📊 Academic Calculation Engine

Each student has five subjects. Every subject has a maximum of 100 marks, giving a maximum total of 500 marks.

### Total marks

\[
\text{Total} = M_1 + M_2 + M_3 + M_4 + M_5
\]

### Percentage

\[
\text{Percentage} = \frac{\text{Total}}{500}\times 100
\]

### Grade rules used in the program

| Percentage | Grade |
|---:|:---:|
| 90% and above | A+ |
| 80% to below 90% | A |
| 70% to below 80% | B |
| 60% to below 70% | C |
| 40% to below 60% | D |
| Below 40% | Fail |

### Division rules used in the program

| Percentage | Division |
|---:|---|
| 60% and above | First Division |
| 45% to below 60% | Second Division |
| 33% to below 45% | Third Division |
| Below 33% | Fail |

## 🏆 Student Ranking

The program compares each student's total marks with the totals of all other students.

- Every student starts with a rank of 1.
- Each student with a strictly higher total increases the current student's rank.
- Students with equal totals receive the same rank.
- This produces competition ranking; for example: `1, 1, 3`.

```mermaid
flowchart TD
    A[Select a Student] --> B[Set Current Rank to 1]
    B --> C[Compare with Every Student]
    C --> D{Other Student Has More Marks?}
    D -->|Yes| E[Increase Current Rank]
    D -->|No| F[Continue Comparison]
    E --> F
    F --> G{All Students Compared?}
    G -->|No| C
    G -->|Yes| H[Store Student Rank]
```

The ranking calculation uses two nested loops, so its time complexity is **O(n²)**, where `n` is the number of students.

## 📈 3D Student Performance Chart

The chart below is an **illustrative example** showing subject-wise marks for five sample students. It is included to make the README visually informative; the current C++ program displays report cards as text and does not generate this chart itself.

![Illustrative 3D student performance chart](assets/student-performance-3d.png)

## 📄 Sample Report Card

Example format of an individual report card:

```text
========== REPORT CARD ==========
Roll Number: 101
Student Name: Rahul

Subject Details:
Maths: 85
English: 90
Science: 88
Computer: 95
Hindi: 80

Total Marks: 438/500
Percentage: 87.60%
Grade: A
Division: First Division
Rank: 2
=================================
```

*The values above are sample data for illustration.*

## 🏗️ Project Structure

```mermaid
flowchart TD
    A[School Report Card Generator] --> B[Subject Structure]
    A --> C[Student Class]
    A --> D[Menu and Operations]
    B --> E[Subject Name and Marks]
    C --> F[Student Details]
    C --> G[Five Subject Records]
    C --> H[Total, Percentage, Grade, Division]
    C --> I[Report Display]
    D --> J[Add / Search / Display / Delete]
    D --> K[Ranking]
    D --> L[Save to File]
    L --> M[(reportcards.txt)]
```

| Component | Responsibility |
|---|---|
| `Subject` structure | Stores one subject's name and marks |
| `Student` class | Stores student details and subject records |
| `calculateTotal()` | Adds marks from all five subjects |
| `calculatePercentage()` | Calculates the student's percentage |
| `calculateGrade()` | Assigns a grade using percentage |
| `calculateDivision()` | Assigns a division using percentage |
| `display()` overloads | Displays a report card to the console or conditionally by roll/name |
| `calculateRanks()` | Calculates ranks across the current student array |
| Menu functions | Perform add, display, search, save, and delete operations |

## 🧠 C++ Concepts Demonstrated

| C++ concept | Where it is used |
|---|---|
| Structures | `Subject` |
| Classes and objects | `Student` |
| Encapsulation | Private student data and public member functions |
| Arrays | Five subject records per student |
| Array of objects | Stores up to ten students |
| Functions | Separates operations into reusable functions |
| Function overloading | Multiple `display()` functions |
| Compile-time polymorphism | Function overloading |
| `do-while` loop | Repeats the main menu |
| `switch` statement | Selects the requested operation |
| Nested loops | Calculates student ranks |
| File handling | Saves report cards with `ofstream` |

## 💾 File Storage

When the user selects **Save Students in File**, the program writes the current student report cards to:

`reportcards.txt`

The file contains the report cards for all students currently stored in the program's array.

**Storage behaviour:** The file is opened in overwrite mode. Saving again replaces the previous file contents with the current records.

## ⚠️ Current Project Scope

- The program supports up to **10 students**.
- Each student has exactly **5 subjects**.
- Subject marks must be between **0 and 100**.
- Roll numbers must be unique while records are in memory.
- Name search uses an exact, case-sensitive match.
- Student records are held in memory during execution.
- Saving writes records to a file, but the program does **not** automatically load saved records when restarted.
- Deleting a student removes the record from the current in-memory array. Save again to update the file.

## 🔮 Future Enhancements

- [ ] Load saved student records when the application starts
- [ ] Use `vector` for a flexible number of students
- [ ] Add edit and update student details
- [ ] Add case-insensitive and partial-name search
- [ ] Generate graphical performance charts from actual student records
- [ ] Export report cards as PDF
- [ ] Add persistent database storage

---

<div align="center">

### ⭐ School Report Card Generator — Project P147

**Built with C++ | Student Records • Academic Analysis • Report Generation**

</div>

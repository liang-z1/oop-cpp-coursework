/******************************************************************************

                              Online C++ Compiler.
               Code, Compile, Run and Debug C++ program online.
Write your code in this editor and press "Run" button to compile and execute it.

*******************************************************************************/

#include <iostream>

int main()
{
  #include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;

const int NUM_LESSONS = 3;
const int MAX_STUDENTS = 100;

struct Student {
    int id;
    string name;
    bool attendance[NUM_LESSONS];
};

void inputStudents(Student students[], int &size);
void markAttendance(Student students[], int size, int lessonNumber);
void displayAttendance(const Student students[], int size);
void saveAllToFile(const Student students[], int size);
void deleteStudent(Student students[], int &size);
void addStudent(Student students[], int &size);
void calculateOverallAttendance(const Student students[], int size);

int main() {
    Student students[MAX_STUDENTS];
    int size = 0;
    int choice;

    do {
        cout << "\n===== Attendance System Menu =====\n";
        cout << "1. Input student details\n";
        cout << "2. Mark attendance for a lesson\n";
        cout << "3. Display attendance\n";
        cout << "4. Save all to file\n";
        cout << "5. Exit\n";
        cout << "7. Delete a student by ID\n";
        cout << "8. Add new student\n";
        cout << "9. Calculate overall attendance rate\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                inputStudents(students, size);
                break;
            case 2: {
                int lesson;
                cout << "Enter lesson number (1-3): ";
                cin >> lesson;
                if (lesson >= 1 && lesson <= NUM_LESSONS)
                    markAttendance(students, size, lesson - 1);
                else
                    cout << "Invalid lesson number.\n";
                break;
            }
            case 3:
                displayAttendance(students, size);
                break;
            case 4:
                saveAllToFile(students, size);
                break;
            case 5:
                cout << "Exiting...\n";
                break;
            case 7:
                deleteStudent(students, size);
                break;
            case 8:
                addStudent(students, size);
                break;
            case 9:
                calculateOverallAttendance(students, size);
                break;
            default:
                cout << "Invalid option. Try again.\n";
        }
    } while (choice != 5);

    return 0;
}


void inputStudents(Student students[], int &size) {
    cout << "Enter number of students: ";
    cin >> size;
    cin.ignore();

    for (int i = 0; i < size; ++i) {
        cout << "Student " << (i + 1) << " ID: ";
        cin >> students[i].id;
        cin.ignore();
        cout << "Student " << (i + 1) << " Name: ";
        getline(cin, students[i].name);
        for (int j = 0; j < NUM_LESSONS; ++j)
            students[i].attendance[j] = false;
    }
}


void markAttendance(Student students[], int size, int lessonNumber) {
    char status;
    cout << "Mark attendance for Lesson " << (lessonNumber + 1) << ":\n";
    for (int i = 0; i < size; ++i) {
        cout << students[i].name << " (ID: " << students[i].id << "): ";
        cin >> status;
        status = toupper(status);
        students[i].attendance[lessonNumber] = (status == 'P');
    }
}


void displayAttendance(const Student students[], int size) {
    cout << "\nAttendance Record (3 Lessons):\n";
    cout << "--------------------------------------------------------------\n";
    cout << "ID\tName\t\tLesson1\tLesson2\tLesson3\tTotal\n";
    cout << "--------------------------------------------------------------\n";
    for (int i = 0; i < size; ++i) {
        cout << students[i].id << "\t" << setw(10) << left << students[i].name << "\t";
        int total = 0;
        for (int j = 0; j < NUM_LESSONS; ++j) {
            cout << (students[i].attendance[j] ? "P\t" : "A\t");
            if (students[i].attendance[j]) total++;
        }
        cout << total << "/" << NUM_LESSONS << endl;
    }
}

void saveAllToFile(const Student students[], int size) {
    ofstream outFile("attendance.txt");
    if (!outFile) {
        cout << "Error opening file.\n";
        return;
    }

    outFile << "Attendance Record (3 Lessons)\n";
    outFile << "--------------------------------------------------------------\n";
    outFile << "ID\tName\t\tLesson1\tLesson2\tLesson3\tTotal\n";
    outFile << "--------------------------------------------------------------\n";

    for (int i = 0; i < size; ++i) {
        outFile << students[i].id << "\t" << setw(10) << left << students[i].name << "\t";
        int total = 0;
        for (int j = 0; j < NUM_LESSONS; ++j) {
            outFile << (students[i].attendance[j] ? "P\t" : "A\t");
            if (students[i].attendance[j]) total++;
        }
        outFile << total << "/" << NUM_LESSONS << "\n";
    }

    outFile.close();
    cout << "Attendance saved to attendance.txt successfully!\n";
}


void deleteStudent(Student students[], int &size) {
    int delID;
    cout << "Enter ID of student to delete: ";
    cin >> delID;

    bool found = false;
    for (int i = 0; i < size; ++i) {
        if (students[i].id == delID) {
            for (int j = i; j < size - 1; ++j) {
                students[j] = students[j + 1];
            }
            size--;
            found = true;
            cout << "Student deleted successfully.\n";
            break;
        }
    }

    if (!found)
        cout << "Student with ID " << delID << " not found.\n";
}


void addStudent(Student students[], int &size) {
    if (size >= MAX_STUDENTS) {
        cout << "Student limit reached. Cannot add more.\n";
        return;
    }

    cout << "Enter new student ID: ";
    cin >> students[size].id;
    cin.ignore();
    cout << "Enter new student name: ";
    getline(cin, students[size].name);
    for (int j = 0; j < NUM_LESSONS; ++j)
        students[size].attendance[j] = false;

    size++;
    cout << "New student added successfully.\n";
}


void calculateOverallAttendance(const Student students[], int size) {
    int totalAttendance = 0;
    int possible = size * NUM_LESSONS;

    for (int i = 0; i < size; ++i)
        for (int j = 0; j < NUM_LESSONS; ++j)
            if (students[i].attendance[j])
                totalAttendance++;

    double rate = (possible == 0) ? 0 : (double)totalAttendance / possible * 100;
    cout << "Overall class attendance rate: " << fixed << setprecision(2) << rate << "%\n";
}

    return 0;
}
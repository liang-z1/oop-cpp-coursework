/******************************************************************************

                              Online C++ Compiler.
               Code, Compile, Run and Debug C++ program online.
Write your code in this editor and press "Run" button to compile and execute it.

*******************************************************************************/

#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

struct Student {
    string name;
    int rollNumber;
    float grades[5]; // 5 subjects
};

void inputStudentData(Student students[], int numStudents) {
    for (int i = 0; i < numStudents; i++) {
        cout << "Enter details for student " << (i + 1) << ":" << endl;
        cout << "Name: ";
        cin >> students[i].name;
        cout << "Roll Number: ";
        cin >> students[i].rollNumber;
        cout << "Enter grades for 5 subjects: ";
        for (int j = 0; j < 5; j++) {
            cin >> students[i].grades[j];
        }
    }
}

float calculateAverage(float grades[]) {
    float sum = 0;
    for (int i = 0; i < 5; i++) {
        sum += grades[i];
    }
    return sum / 5;
}

void printHighestAverage(Student students[], int numStudents) {
    int highestIndex = 0;
    float highestAvg = calculateAverage(students[0].grades);
    
    for (int i = 1; i < numStudents; i++) {
        float currentAvg = calculateAverage(students[i].grades);
        if (currentAvg > highestAvg) {
            highestAvg = currentAvg;
            highestIndex = i;
        }
    }
    
    cout << "\nStudent with highest average:" << endl;
    cout << "Name: " << students[highestIndex].name << endl;
    cout << "Roll Number: " << students[highestIndex].rollNumber << endl;
    cout << "Average: " << fixed << setprecision(2) << highestAvg << endl;
}

int main() {
    const int numStudents = 3;
    Student students[numStudents];
    
    inputStudentData(students, numStudents);
    printHighestAverage(students, numStudents);
    
    return 0;
}

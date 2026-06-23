/******************************************************************************

                              Online C++ Compiler.
               Code, Compile, Run and Debug C++ program online.
Write your code in this editor and press "Run" button to compile and execute it.

*******************************************************************************/

#include <iostream>
#include <iomanip>
using namespace std;

void inputTemperatures(float temps[][4], int cities) {
    string cityNames[] = {"City A", "City B", "City C", "City D", "City E", "City F", "City G"};
    
    for (int i = 0; i < cities; i++) {
        cout << "Enter temperatures for " << cityNames[i] << " (4 days): ";
        for (int j = 0; j < 4; j++) {
            cin >> temps[i][j];
        }
    }
}

float calculateAverage(float temps[], int days) {
    float sum = 0;
    for (int i = 0; i < days; i++) {
        sum += temps[i];
    }
    return sum / days;
}

void displayAverages(float temps[][4], int cities) {
    string cityNames[] = {"City A", "City B", "City C", "City D", "City E", "City F", "City G"};
    
    cout << "\nAverage temperatures per city:" << endl;
    for (int i = 0; i < cities; i++) {
        float avg = calculateAverage(temps[i], 4);
        cout << cityNames[i] << ": " << fixed << setprecision(2) << avg << "°C" << endl;
    }
}

void displayHighestTemp(float temps[][4], int cities) {
    string cityNames[] = {"City A", "City B", "City C", "City D", "City E", "City F", "City G"};
    
    float highest = temps[0][0];
    int highestCity = 0, highestDay = 0;
    
    for (int i = 0; i < cities; i++) {
        for (int j = 0; j < 4; j++) {
            if (temps[i][j] > highest) {
                highest = temps[i][j];
                highestCity = i;
                highestDay = j;
            }
        }
    }
    
    cout << "\nHighest temperature recorded:" << endl;
    cout << "City: " << cityNames[highestCity] << endl;
    cout << "Day: " << (highestDay + 1) << endl;
    cout << "Temperature: " << fixed << setprecision(2) << highest << "°C" << endl;
}

int main() {
    const int cities = 7;
    float temps[cities][4];
    
    inputTemperatures(temps, cities);
    displayAverages(temps, cities);
    displayHighestTemp(temps, cities);
    
    return 0;
}
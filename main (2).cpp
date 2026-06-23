/******************************************************************************

                              Online C++ Compiler.
               Code, Compile, Run and Debug C++ program online.
Write your code in this editor and press "Run" button to compile and execute it.

*******************************************************************************/

#include <iostream>
using namespace std;

void initializeSeating(int cinema[][6], int rows) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < 6; j++) {
            cinema[i][j] = 0; // 0 = available, 1 = booked
        }
    }
}

void displaySeating(int cinema[][6], int rows) {
    cout << "\nCinema Seating Arrangement:" << endl;
    cout << "  1 2 3 4 5 6" << endl;
    for (int i = 0; i < rows; i++) {
        cout << (i + 1) << " ";
        for (int j = 0; j < 6; j++) {
            cout << cinema[i][j] << " ";
        }
        cout << endl;
    }
}

bool bookSeat(int cinema[][6], int rows, int row, int col) {
    if (row < 1 || row > rows || col < 1 || col > 6) {
        cout << "Invalid seat position!" << endl;
        return false;
    }
    
    if (cinema[row-1][col-1] == 1) {
        cout << "Seat already booked!" << endl;
        return false;
    }
    
    cinema[row-1][col-1] = 1;
    cout << "Seat booked successfully!" << endl;
    return true;
}

int countAvailableSeats(int cinema[][6], int rows) {
    int count = 0;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < 6; j++) {
            if (cinema[i][j] == 0) {
                count++;
            }
        }
    }
    return count;
}

int main() {
    const int rows = 5;
    int cinema[rows][6];
    
    initializeSeating(cinema, rows);
    displaySeating(cinema, rows);
    
    int row, col;
    cout << "\nEnter row and column to book seat: ";
    cin >> row >> col;
    
    bookSeat(cinema, rows, row, col);
    displaySeating(cinema, rows);
    
    cout << "\nAvailable seats: " << countAvailableSeats(cinema, rows) << endl;
    
    return 0;
}
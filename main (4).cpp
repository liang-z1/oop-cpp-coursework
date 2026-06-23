/******************************************************************************

                              Online C++ Compiler.
               Code, Compile, Run and Debug C++ program online.
Write your code in this editor and press "Run" button to compile and execute it.

*******************************************************************************/

#include <iostream>
#include <string>
using namespace std;

struct Book {
    string title;
    string author;
    int bookID;
    bool isAvailable;
};

void addBooks(Book library[], int numBooks) {
    for (int i = 0; i < numBooks; i++) {
        cout << "Enter details for book " << (i + 1) << ":" << endl;
        cout << "Title: ";
        cin.ignore();
        getline(cin, library[i].title);
        cout << "Author: ";
        getline(cin, library[i].author);
        cout << "Book ID: ";
        cin >> library[i].bookID;
        library[i].isAvailable = true; // Initially all books are available
        cout << endl;
    }
}

void displayAvailableBooks(Book library[], int numBooks) {
    cout << "\n=== Available Books ===" << endl;
    cout << "ID\tTitle\t\tAuthor" << endl;
    cout << "----------------------------------------" << endl;
    
    bool hasAvailable = false;
    for (int i = 0; i < numBooks; i++) {
        if (library[i].isAvailable) {
            cout << library[i].bookID << "\t" 
                 << library[i].title << "\t\t" 
                 << library[i].author << endl;
            hasAvailable = true;
        }
    }
    
    if (!hasAvailable) {
        cout << "No books available for borrowing." << endl;
    }
}

bool borrowBook(Book library[], int numBooks, int bookID) {
    for (int i = 0; i < numBooks; i++) {
        if (library[i].bookID == bookID) {
            if (library[i].isAvailable) {
                library[i].isAvailable = false;
                cout << "Book '" << library[i].title << "' borrowed successfully!" << endl;
                return true;
            } else {
                cout << "Book is already borrowed!" << endl;
                return false;
            }
        }
    }
    cout << "Book with ID " << bookID << " not found!" << endl;
    return false;
}

int main() {
    const int numBooks = 5;
    Book library[numBooks];
    
    // Add 5 books to the library
    cout << "=== Library Book Entry System ===" << endl;
    addBooks(library, numBooks);
    
    // Display available books
    displayAvailableBooks(library, numBooks);
    
    // Borrow book functionality
    int bookID;
    char choice;
    
    do {
        cout << "\nEnter Book ID to borrow (or 0 to exit): ";
        cin >> bookID;
        
        if (bookID != 0) {
            borrowBook(library, numBooks, bookID);
            displayAvailableBooks(library, numBooks);
        }
        
        if (bookID != 0) {
            cout << "Do you want to borrow another book? (y/n): ";
            cin >> choice;
        }
        
    } while (bookID != 0 && (choice == 'y' || choice == 'Y'));
    
    cout << "Thank you for using the Library System!" << endl;
    return 0;
}
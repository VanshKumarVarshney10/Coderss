#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

struct Book {
    int bookID;
    string title;
    string author;
    bool isAvailable;
    string borrowedBy;
};

vector<Book> library;

void addBook() {
    Book newBook;
    cout << "\n--- Add New Book ---\n";
    cout << "Enter Book ID: ";
    cin >> newBook.bookID;
    cout << "Enter Book Title: ";
    cin.ignore();
    getline(cin, newBook.title);
    cout << "Enter Author Name: ";
    getline(cin, newBook.author);
    newBook.isAvailable = true;
    newBook.borrowedBy = "";
    
    library.push_back(newBook);
    cout << "Book added successfully!\n";
}

void displayBooks() {
    cout << "\n===== Library Books =====";
    if (library.empty()) {
        cout << "\nNo books in library!\n";
        return;
    }
    
    for (const auto& book : library) {
        cout << "\nID: " << book.bookID;
        cout << "\nTitle: " << book.title;
        cout << "\nAuthor: " << book.author;
        cout << "\nStatus: " << (book.isAvailable ? "Available" : "Borrowed by " + book.borrowedBy);
        cout << "\n---\n";
    }
}

void borrowBook() {
    int bookID;
    string borrower;
    cout << "\n--- Borrow Book ---\n";
    cout << "Enter Book ID: ";
    cin >> bookID;
    cout << "Enter Your Name: ";
    cin.ignore();
    getline(cin, borrower);
    
    for (auto& book : library) {
        if (book.bookID == bookID) {
            if (book.isAvailable) {
                book.isAvailable = false;
                book.borrowedBy = borrower;
                cout << "Book borrowed successfully!\n";
            } else {
                cout << "Book not available! Borrowed by: " << book.borrowedBy << "\n";
            }
            return;
        }
    }
    cout << "Book not found!\n";
}

void returnBook() {
    int bookID;
    cout << "\n--- Return Book ---\n";
    cout << "Enter Book ID: ";
    cin >> bookID;
    
    for (auto& book : library) {
        if (book.bookID == bookID) {
            if (!book.isAvailable) {
                book.isAvailable = true;
                book.borrowedBy = "";
                cout << "Book returned successfully!\n";
            } else {
                cout << "This book is already available!\n";
            }
            return;
        }
    }
    cout << "Book not found!\n";
}

void searchBook() {
    string title;
    cout << "\n--- Search Book ---\n";
    cout << "Enter Book Title: ";
    cin.ignore();
    getline(cin, title);
    
    bool found = false;
    for (const auto& book : library) {
        if (book.title.find(title) != string::npos) {
            cout << "\nFound: " << book.title << " by " << book.author;
            cout << "\nStatus: " << (book.isAvailable ? "Available" : "Borrowed") << "\n";
            found = true;
        }
    }
    if (!found) cout << "No books found with that title!\n";
}

void displayMenu() {
    cout << "\n===== Library Management System =====";
    cout << "\n1. Add Book";
    cout << "\n2. Display All Books";
    cout << "\n3. Borrow Book";
    cout << "\n4. Return Book";
    cout << "\n5. Search Book";
    cout << "\n6. Exit";
    cout << "\nEnter your choice: ";
}

int main() {
    int choice;
    while (true) {
        displayMenu();
        cin >> choice;
        
        switch (choice) {
            case 1:
                addBook();
                break;
            case 2:
                displayBooks();
                break;
            case 3:
                borrowBook();
                break;
            case 4:
                returnBook();
                break;
            case 5:
                searchBook();
                break;
            case 6:
                cout << "Thank you for using Library System!\n";
                return 0;
            default:
                cout << "Invalid choice!\n";
        }
    }
}

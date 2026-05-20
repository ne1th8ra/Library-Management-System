#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;

class Book {
private:
    int bookID;
    char title[50];
    char author[50];
    bool issued;

public:
    void addBook() {
        cout << "Enter Book ID: ";
        cin >> bookID;

        cin.ignore();

        cout << "Enter Book Title: ";
        cin.getline(title, 50);

        cout << "Enter Author Name: ";
        cin.getline(author, 50);

        issued = false;
    }

    void displayBook() const {
        cout << "\nBook ID : " << bookID;
        cout << "\nTitle   : " << title;
        cout << "\nAuthor  : " << author;
        cout << "\nStatus  : " << (issued ? "Issued" : "Available");
        cout << "\n---------------------------\n";
    }

    int getBookID() const {
        return bookID;
    }

    char* getTitle() {
        return title;
    }

    char* getAuthor() {
        return author;
    }

    bool isIssued() const {
        return issued;
    }

    void issueBook() {
        if (!issued) {
            issued = true;
            cout << "Book issued successfully!\n";
        } else {
            cout << "Book is already issued.\n";
        }
    }

    void returnBook() {
        if (issued) {
            issued = false;
            cout << "Book returned successfully!\n";
        } else {
            cout << "Book was not issued.\n";
        }
    }
};

// Add Book
void writeBook() {
    Book bk;

    ofstream outFile("library.dat", ios::binary | ios::app);

    bk.addBook();

    outFile.write(reinterpret_cast<char*>(&bk), sizeof(bk));

    outFile.close();

    cout << "Book added successfully!\n";
}

// Display All Books
void displayAllBooks() {
    Book bk;

    ifstream inFile("library.dat", ios::binary);

    if (!inFile) {
        cout << "File not found!\n";
        return;
    }

    while (inFile.read(reinterpret_cast<char*>(&bk), sizeof(bk))) {
        bk.displayBook();
    }

    inFile.close();
}

// Search by Title
void searchByTitle() {
    Book bk;
    char searchTitle[50];
    bool found = false;

    cin.ignore();

    cout << "Enter title to search: ";
    cin.getline(searchTitle, 50);

    ifstream inFile("library.dat", ios::binary);

    while (inFile.read(reinterpret_cast<char*>(&bk), sizeof(bk))) {
        if (strcmp(bk.getTitle(), searchTitle) == 0) {
            bk.displayBook();
            found = true;
        }
    }

    inFile.close();

    if (!found)
        cout << "Book not found.\n";
}

// Search by Author
void searchByAuthor() {
    Book bk;
    char searchAuthor[50];
    bool found = false;

    cin.ignore();

    cout << "Enter author name to search: ";
    cin.getline(searchAuthor, 50);

    ifstream inFile("library.dat", ios::binary);

    while (inFile.read(reinterpret_cast<char*>(&bk), sizeof(bk))) {
        if (strcmp(bk.getAuthor(), searchAuthor) == 0) {
            bk.displayBook();
            found = true;
        }
    }

    inFile.close();

    if (!found)
        cout << "No books found by this author.\n";
}

// Issue Book
void issueBook() {
    Book bk;
    int id;
    bool found = false;

    cout << "Enter Book ID to issue: ";
    cin >> id;

    fstream file("library.dat", ios::binary | ios::in | ios::out);

    while (file.read(reinterpret_cast<char*>(&bk), sizeof(bk)) && !found) {
        if (bk.getBookID() == id) {

            bk.issueBook();

            int pos = -1 * sizeof(bk);

            file.seekp(pos, ios::cur);

            file.write(reinterpret_cast<char*>(&bk), sizeof(bk));

            found = true;
        }
    }

    file.close();

    if (!found)
        cout << "Book not found.\n";
}

// Return Book
void returnBook() {
    Book bk;
    int id;
    bool found = false;

    cout << "Enter Book ID to return: ";
    cin >> id;

    fstream file("library.dat", ios::binary | ios::in | ios::out);

    while (file.read(reinterpret_cast<char*>(&bk), sizeof(bk)) && !found) {
        if (bk.getBookID() == id) {

            bk.returnBook();

            int pos = -1 * sizeof(bk);

            file.seekp(pos, ios::cur);

            file.write(reinterpret_cast<char*>(&bk), sizeof(bk));

            found = true;
        }
    }

    file.close();

    if (!found)
        cout << "Book not found.\n";
}

// Main Function
int main() {

    int choice;

    do {
        cout << "\n====== LIBRARY MANAGEMENT SYSTEM ======\n";
        cout << "1. Add Book\n";
        cout << "2. Display All Books\n";
        cout << "3. Search by Title\n";
        cout << "4. Search by Author\n";
        cout << "5. Issue Book\n";
        cout << "6. Return Book\n";
        cout << "7. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {

        case 1:
            writeBook();
            break;

        case 2:
            displayAllBooks();
            break;

        case 3:
            searchByTitle();
            break;

        case 4:
            searchByAuthor();
            break;

        case 5:
            issueBook();
            break;

        case 6:
            returnBook();
            break;

        case 7:
            cout << "Exiting program...\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 7);

    return 0;
}
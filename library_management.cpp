
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
using namespace std;

class Book {
public:
    int bookId;
    string title;
    string author;
    bool issued;
};

void addBook() {
    Book b;

    cout << "\nEnter Book ID: ";
    cin >> b.bookId;
    cin.ignore();

    cout << "Enter Title: ";
    getline(cin, b.title);

    cout << "Enter Author: ";
    getline(cin, b.author);

    b.issued = false;

    ofstream file("library.txt", ios::app);
    file << b.bookId << "|"
         << b.title << "|"
         << b.author << "|"
         << b.issued << endl;

    file.close();

    cout << "\nBook Added Successfully!\n";
}

void displayBooks() {
    ifstream file("library.txt");

    string line;

    cout << "\n===== BOOK RECORDS =====\n";

    while (getline(file, line)) {
        stringstream ss(line);

        string id, title, author, issued;

        getline(ss, id, '|');
        getline(ss, title, '|');
        getline(ss, author, '|');
        getline(ss, issued, '|');

        cout << "\n---------------------------";
        cout << "\nBook ID : " << id;
        cout << "\nTitle   : " << title;
        cout << "\nAuthor  : " << author;
        cout << "\nStatus  : "
             << (issued == "1" ? "Issued" : "Available");
        cout << "\n---------------------------";
    }

    file.close();
}

void searchByTitle() {
    cin.ignore();
    string searchTitle;

    cout << "\nEnter Title: ";
    getline(cin, searchTitle);

    ifstream file("library.txt");
    string line;
    bool found = false;

    while (getline(file, line)) {
        stringstream ss(line);

        string id, title, author, issued;

        getline(ss, id, '|');
        getline(ss, title, '|');
        getline(ss, author, '|');
        getline(ss, issued, '|');

        if (title == searchTitle) {
            cout << "\nBook Found!";
            cout << "\nBook ID : " << id;
            cout << "\nTitle   : " << title;
            cout << "\nAuthor  : " << author << endl;
            found = true;
        }
    }

    if (!found)
        cout << "\nBook Not Found!\n";
}

void searchByAuthor() {
    cin.ignore();
    string searchAuthor;

    cout << "\nEnter Author Name: ";
    getline(cin, searchAuthor);

    ifstream file("library.txt");
    string line;
    bool found = false;

    while (getline(file, line)) {
        stringstream ss(line);

        string id, title, author, issued;

        getline(ss, id, '|');
        getline(ss, title, '|');
        getline(ss, author, '|');
        getline(ss, issued, '|');

        if (author == searchAuthor) {
            cout << "\nBook ID : " << id;
            cout << "\nTitle   : " << title;
            cout << "\nAuthor  : " << author;
            cout << "\n-------------------";
            found = true;
        }
    }

    if (!found)
        cout << "\nNo Books Found!\n";
}

void issueBook() {
    int issueId;

    cout << "\nEnter Book ID to Issue: ";
    cin >> issueId;

    ifstream file("library.txt");

    vector<string> books;
    string line;
    bool found = false;

    while (getline(file, line)) {
        stringstream ss(line);

        string id, title, author, issued;

        getline(ss, id, '|');
        getline(ss, title, '|');
        getline(ss, author, '|');
        getline(ss, issued, '|');

        if (stoi(id) == issueId) {
            found = true;

            if (issued == "0") {
                line = id + "|" + title + "|" + author + "|1";
                cout << "\nBook Issued Successfully!\n";
            } else {
                cout << "\nBook Already Issued!\n";
            }
        }

        books.push_back(line);
    }

    file.close();

    ofstream out("library.txt");

    for (string b : books)
        out << b << endl;

    out.close();

    if (!found)
        cout << "\nBook Not Found!\n";
}

void returnBook() {
    int returnId;

    cout << "\nEnter Book ID to Return: ";
    cin >> returnId;

    ifstream file("library.txt");

    vector<string> books;
    string line;
    bool found = false;

    while (getline(file, line)) {
        stringstream ss(line);

        string id, title, author, issued;

        getline(ss, id, '|');
        getline(ss, title, '|');
        getline(ss, author, '|');
        getline(ss, issued, '|');

        if (stoi(id) == returnId) {
            found = true;

            if (issued == "1") {
                line = id + "|" + title + "|" + author + "|0";
                cout << "\nBook Returned Successfully!\n";
            } else {
                cout << "\nBook Was Not Issued!\n";
            }
        }

        books.push_back(line);
    }

    file.close();

    ofstream out("library.txt");

    for (string b : books)
        out << b << endl;

    out.close();

    if (!found)
        cout << "\nBook Not Found!\n";
}

int main() {
    int choice;

    do {
        cout << "\n\n===== LIBRARY MANAGEMENT SYSTEM =====";
        cout << "\n1. Add Book";
        cout << "\n2. Display Books";
        cout << "\n3. Search By Title";
        cout << "\n4. Search By Author";
        cout << "\n5. Issue Book";
        cout << "\n6. Return Book";
        cout << "\n7. Exit";
        cout << "\nEnter Choice: ";

        cin >> choice;

        switch(choice) {
            case 1:
                addBook();
                break;
            case 2:
                displayBooks();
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
                cout << "\nThank You!\n";
                break;
            default:
                cout << "\nInvalid Choice!\n";
        }

    } while(choice != 7);

    return 0;
}

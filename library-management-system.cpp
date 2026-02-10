#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;

class Book {
public:
    int id;
    string title, author;
    int quantity;

    void input() {
        cout << "Enter Book ID: ";
        cin >> id;
        cout << "Enter Title: ";
        cin.ignore();
        getline(cin, title);
        cout << "Enter Author: ";
        getline(cin, author);
        cout << "Enter Quantity: ";
        cin >> quantity;
    }

    void display() const {
        cout << left << setw(8) << id
             << setw(25) << title
             << setw(20) << author
             << quantity << endl;
    }
};

void addBook() {
    Book b;
    ofstream fout("library.txt", ios::app);

    if (!fout) {
        cout << "File error!\n";
        return;
    }

    b.input();
    fout << b.id << "|" << b.title << "|" << b.author << "|" << b.quantity << endl;

    fout.close();
    cout << "\nBook Added Successfully!\n";
}

void viewBooks() {
    Book b;
    ifstream fin("library.txt");

    if (!fin) {
        cout << "No records found!\n";
        return;
    }

    cout << "\nID      Title                    Author              Qty\n";
    cout << "-------------------------------------------------------------\n";

    while (getline(fin, b.title, '|')) {
        b.id = stoi(b.title);
        getline(fin, b.title, '|');
        getline(fin, b.author, '|');
        fin >> b.quantity;
        fin.ignore();
        b.display();
    }

    fin.close();
}

void issueBook() {
    ifstream fin("library.txt");
    ofstream fout("temp.txt");

    int id;
    bool found = false;

    cout << "Enter Book ID to Issue: ";
    cin >> id;

    Book b;

    while (getline(fin, b.title, '|')) {
        b.id = stoi(b.title);
        getline(fin, b.title, '|');
        getline(fin, b.author, '|');
        fin >> b.quantity;
        fin.ignore();

        if (b.id == id && b.quantity > 0) {
            b.quantity--;
            found = true;
            cout << "Book Issued Successfully!\n";
        }

        fout << b.id << "|" << b.title << "|" << b.author << "|" << b.quantity << endl;
    }

    fin.close();
    fout.close();

    remove("library.txt");
    rename("temp.txt", "library.txt");

    if (!found)
        cout << "Book not available or ID not found!\n";
}

void returnBook() {
    ifstream fin("library.txt");
    ofstream fout("temp.txt");

    int id;
    bool found = false;

    cout << "Enter Book ID to Return: ";
    cin >> id;

    Book b;

    while (getline(fin, b.title, '|')) {
        b.id = stoi(b.title);
        getline(fin, b.title, '|');
        getline(fin, b.author, '|');
        fin >> b.quantity;
        fin.ignore();

        if (b.id == id) {
            b.quantity++;
            found = true;
            cout << "Book Returned Successfully!\n";
        }

        fout << b.id << "|" << b.title << "|" << b.author << "|" << b.quantity << endl;
    }

    fin.close();
    fout.close();

    remove("library.txt");
    rename("temp.txt", "library.txt");

    if (!found)
        cout << "Book ID not found!\n";
}

int main() {
    int choice;

    do {
        cout << "\n====== Library Management System ======\n";
        cout << "1. Add Book\n";
        cout << "2. View Books\n";
        cout << "3. Issue Book\n";
        cout << "4. Return Book\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1: addBook(); break;
        case 2: viewBooks(); break;
        case 3: issueBook(); break;
        case 4: returnBook(); break;
        case 5: cout << "Exiting Program...\n"; break;
        default: cout << "Invalid Choice!\n";
        }

    } while (choice != 5);

    return 0;
}

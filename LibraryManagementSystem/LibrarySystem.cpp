/*
COS2614 Assignment 1
Name: Nkosinathi Bohlale Lamola
Student number: 24737887
*/
//LIBRARYSYSTEM  file
#include "LibrarySystem.h"
#include <string>

using namespace std;

//LibraryItem implementation
LibraryItem::LibraryItem(string title, string author, bool isBorrowed, string id )
    :title(title),author(author), isBorrowed(isBorrowed),id(id) {}

string LibraryItem::getTitle() const { return title; }
string LibraryItem::getAuthor() const { return author; }
bool LibraryItem::getBorrowedStatus() const { return isBorrowed; }
string LibraryItem::getId() const { return id; }

void LibraryItem::setTitle(string t) { title = t; }
void LibraryItem::setAuthor(string a) { author = a; }
void LibraryItem::setBorrowedStatus(bool status) { isBorrowed = status; }
void LibraryItem::setId(string i_d) { id = i_d; }

//Function for borrowing a library item
void LibraryItem::borrowItem(string bId)
{
    isBorrowed = true;
    id = bId;
}

//Function for returning library  items
void LibraryItem::returnItem()
{
    isBorrowed = false;
    id = "";
}

//Book implementation
Book::Book(string title, string author, string genre, bool isBorrowed, string id )
    :LibraryItem(title, author, isBorrowed, id), genre(genre) {}

void Book::displayInfo(size_t index) const
{
    cout << index << ". [Book] Title: " << getTitle() << " | Author: " << getAuthor() << " | Genre: " << genre
         << " | Borrowed: " << (getBorrowedStatus() ? "Yes (Borrower ID: " + getId() + ")" : "No") << endl;
}

string Book::serialize() const
{
    return "Book|" + getTitle() + "|" + getAuthor()  + "|" + genre + "|" + to_string(getBorrowedStatus()) + "|" + getId();
}

//Magazine implementation
Magazine::Magazine(string title, string author, int issueNumber, bool isBorrowed, string id )
    :LibraryItem(title, author, isBorrowed, id), issueNumber(issueNumber) {}

void Magazine::displayInfo(size_t index) const
{
    cout << index << ". [Magazine] Title: " << getTitle() << " | Author: " << getAuthor() << " | Issue Number: " << issueNumber
         << " | Borrowed: " << (getBorrowedStatus() ? "Yes (Borrower ID: " + getId() + ")" : "No") << endl;
}

string Magazine::serialize() const
{
    return "Magazine|" + getTitle() + "|" + getAuthor()  + "|" + to_string(issueNumber) + "|" + to_string(getBorrowedStatus()) + "|" + getId();
}

//LibrarySystem Implementation
LibrarySystem::LibrarySystem()
{
    loadFromFile();
}

void LibrarySystem::loadFromFile()
{
    ifstream file("library_data.txt");
    string line;
    while (getline(file, line))
    {
        stringstream ss(line);
        string type;
        getline(ss, type, '|');
        try
        {
            if (type == "Book")
            {
                string title , author, genre, borrowedStr, id;
                getline(ss, title, '|');
                getline(ss, author, '|');
                getline(ss, genre, '|');
                getline(ss, borrowedStr, '|');
                getline(ss, id, '|');
                bool borrowed = stoi(borrowedStr);
                items.push_back(make_shared<Book>(title , author, genre, borrowed, id));
            }
            else if(type == "Magazine")
            {
                string title , author, issueStr, borrowedStr, id;
                getline(ss, title, '|');
                getline(ss, author, '|');
                getline(ss, issueStr, '|');
                getline(ss, borrowedStr, '|');
                getline(ss, id, '|');
                int issue = stoi(issueStr);
                bool borrowed = stoi(borrowedStr);
                items.push_back(make_shared<Magazine>(title , author, issue, borrowed, id));
            }
        }
        catch (...)
        {
            cerr << "Error loading item! \n";
        }
    }
}
//Function for  saving
void LibrarySystem::saveToFile()
{
    ofstream file("library_data.txt");
    for (auto& item : items)
        file << item->serialize() << endl;
}
//Function for adding books
void LibrarySystem::addBook()
{
    string title, author, genre;
    cout << "Enter book title: ";
    cin.ignore();
    getline(cin, title);
    cout << "Enter book author: ";
    getline(cin, author);
    cout << "Enter book genre: ";
    getline(cin, genre);
    items.push_back(make_shared<Book>(title, author, genre, false, ""));
    saveToFile();
    cout << "Book added.\n";
}
//Function for adding magazine
void LibrarySystem::addMagazine()
{
    string title, author;
    int issue;
    cout << "Enter magazine title: ";
    cin.ignore();
    getline(cin, title);
    cout << "Enter magazine author: ";
    getline(cin, author);
    cout << "Enter magazine issue number: ";
    while (!(cin >> issue))
    {
        cout << "Invalid input. Try again: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    items.push_back(make_shared<Magazine>(title, author, issue, false, ""));
    saveToFile();
    cout << "Magazine added.\n";
}
//Function for searching item
void LibrarySystem::searchItem()
{
    string keyword;
    cout << "Enter title keyword: ";
    cin.ignore();
    getline(cin, keyword);
    transform(keyword.begin(), keyword.end(), keyword.begin(), ::tolower);
    bool found = false;
    for (size_t i = 0; i < items.size(); ++i)
    {
        string title = items[i]->getTitle();
        transform(title.begin(), title.end(), title.begin(), ::tolower);
        if (title.find(keyword) != string::npos)
        {
            items[i]->displayInfo(i + 1);
            found = true;
        }
    }
    if (!found) cout << "No items found. \n";
}
//Function for display
void LibrarySystem::displayItems()
{
    for (size_t i = 0; i < items.size(); ++i)
    {
        items[i]->displayInfo(i + 1);
    }
}
//Function for borrowing
void LibrarySystem::borrowItem()
{
    size_t index;
    string id;
    displayItems();
    cout << "Enter number of the item to borrow: ";
    while (!(cin >> index) || index < 1 || index > items.size())
    {
        cout << "Invalid input. Try again: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    if (items[index - 1]->getBorrowedStatus())
    {
        cout << "Item already borrowed. \n";
        return;
    }
    cout << "Enter your 13-digit ID number: ";
    cin.ignore();
    getline(cin, id);
    while(id.length() != 13 || !all_of(id.begin(), id.end(), ::isdigit))
    {
        cout << "Invalid ID number length. Enter your 13-digit ID number: ";
        getline(cin, id);
    }
    items[index - 1]->borrowItem(id);
    saveToFile();
    cout << "Item borrowed! \n";
}

void LibrarySystem::returnItem()
{
    size_t index;
    displayItems();
    cout << "Enter item number to return: ";
    while (!(cin >> index) || index < 1 || index > items.size())
    {
        cout << "Invalid input. Try again: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    if (!items[index - 1]->getBorrowedStatus())
    {
        cout << "Item is not currently borrowed.\n";
        return;
    }
    items[index - 1]->returnItem();
    saveToFile();
    cout << "Item returned successfully.\n";
}

void LibrarySystem::run()
{
    int choice;
    cout << "Welcome to the Library Management System!\n";
    do {
        cout << "\n===== Library Menu =====\n";
        cout << "1. Add Book\n";
        cout << "2. Add Magazine\n";
        cout << "3. Search Items\n";
        cout << "4. Display All Items\n";
        cout << "5. Borrow Item\n";
        cout << "6. Return Item\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";

        while (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        switch (choice) {
            case 1: addBook(); break;
            case 2: addMagazine(); break;
            case 3: searchItem(); break;
            case 4: displayItems(); break;
            case 5: borrowItem(); break;
            case 6: returnItem(); break;
            case 0: cout << "Exiting the system. Goodbye!\n"; break;
            default: cout << "Invalid menu choice. Try again.\n";
        }
    } while (choice != 0);
}

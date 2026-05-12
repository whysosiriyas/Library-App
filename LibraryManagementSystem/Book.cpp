#include "Book.h"
#include <iostream>
using namespace std;

Book::Book(string title, string author, string genre, bool isBorrowed, string id)
    : LibraryItem(title, author, isBorrowed, id), genre(genre) {}

void Book::displayInfo(size_t index) const {
    cout << index << ". [Book] Title: " << title << " | Author: " << author
         << " | Genre: " << genre << " | Borrowed: "
         << (isBorrowed ? "Yes (Borrower ID: " + id + ")" : "No") << endl;
}

string Book::serialize() const {
    return "Book|" + title + "|" + author + "|" + genre + "|" + to_string(isBorrowed) + "|" + id;
}

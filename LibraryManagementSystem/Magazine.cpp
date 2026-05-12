#include "Magazine.h"
#include <iostream>
using namespace std;

Magazine::Magazine(string title, string author, int issueNumber, bool isBorrowed, string id)
    : LibraryItem(title, author, isBorrowed, id), issueNumber(issueNumber) {}

void Magazine::displayInfo(size_t index) const {
    cout << index << ". [Magazine] Title: " << title << " | Author: " << author
         << " | Issue: " << issueNumber << " | Borrowed: "
         << (isBorrowed ? "Yes (Borrower ID: " + id + ")" : "No") << endl;
}

string Magazine::serialize() const {
    return "Magazine|" + title + "|" + author + "|" + to_string(issueNumber) + "|" + to_string(isBorrowed) + "|" + id;
}

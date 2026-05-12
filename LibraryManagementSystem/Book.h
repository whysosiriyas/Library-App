#ifndef BOOK_H_INCLUDED
#define BOOK_H_INCLUDED

#include "LibraryItem.h"

class Book : public LibraryItem {
private:
    string genre;

public:
    Book(string title, string author, string genre, bool isBorrowed = false, string id = "");

    void displayInfo(size_t index) const override;
    string serialize() const override;
};

#endif // BOOK_H_INCLUDED

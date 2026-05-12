#ifndef LIBRARYITEM_H_INCLUDED
#define LIBRARYITEM_H_INCLUDED

#include <string>
using namespace std;

class LibraryItem {
protected:
    string title;
    string author;
    bool isBorrowed;
    string id;

public:
    LibraryItem(string title, string author, bool isBorrowed = false, string id = "");
    virtual ~LibraryItem() {}

    string getTitle() const;
    string getAuthor() const;
    bool getBorrowedStatus() const;
    string getid() const;

    void borrowItem(string bId);
    void returnItem();

    virtual void displayInfo(size_t index) const = 0;
    virtual string serialize() const = 0;
};

#endif // LIBRARYITEM_H_INCLUDED

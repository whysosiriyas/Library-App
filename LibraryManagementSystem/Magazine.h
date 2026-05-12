#ifndef MAGAZINE_H_INCLUDED
#define MAGAZINE_H_INCLUDED

#include "LibraryItem.h"

class Magazine : public LibraryItem {
private:
    int issueNumber;

public:
    Magazine(string title, string author, int issueNumber, bool isBorrowed = false, string id = "");

    void displayInfo(size_t index) const override;
    string serialize() const override;
};

#endif // MAGAZINE_H_INCLUDED

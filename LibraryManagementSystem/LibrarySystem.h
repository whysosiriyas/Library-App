/*
COS2614 Assignment 1
Name: Nkosinathi Bohlale Lamola
Student number: 24737887
*/
//LIBRARYSYSTEM Header file
#ifndef LIBRARYSYSTEM_H
#define LIBRARYSYSTEM_H
#include <iostream>
#include <vector>
#include <fstream>
#include <memory>
#include <sstream>
#include <limits>
#include <algorithm>
using namespace std;
class LibraryItem
{
private:
    string id;
    string title;
    string author;
    bool isBorrowed;
public:
    LibraryItem(string title, string author, bool isBorrowed = false, string id = "");
    string getId() const;
    string getTitle() const;
    string getAuthor() const;
    bool getBorrowedStatus() const;

    void setTitle(string t);
    void setAuthor(string a);
    void setBorrowedStatus(bool status);
    void setId(string i_d);

    void borrowItem(string bId);
    void returnItem();
    virtual void displayInfo(size_t index) const = 0;
    virtual string serialize() const = 0;

    virtual ~LibraryItem() {}
};
class Book : public LibraryItem
{
private:
    string genre;
public:
    Book(string title, string author, string genre, bool isBorrowed = false, string id = "");
    virtual void displayInfo(size_t index) const override;
    virtual string serialize() const override;
};
class Magazine : public LibraryItem
{
private:
    int issueNumber;
public:
    Magazine(string title, string author, int issueNumber, bool isBorrowed = false, string id = "");
    virtual void displayInfo(size_t index) const override;
    virtual string serialize() const override;
};
class LibrarySystem
{
private:
    vector<shared_ptr<LibraryItem>> items;
    void loadFromFile();
    void saveToFile();
public:
    LibrarySystem();
    void displayItems();
    void addBook();
    void addMagazine();
    void searchItem();
    void borrowItem();
    void returnItem();
    void run();
};
#endif

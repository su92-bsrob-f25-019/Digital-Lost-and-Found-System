#ifndef ITEM_H
#define ITEM_H

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// Abstract base class for all item reports.
class Item
{
private:
    int id;
    string name, category, color;
    string location, date, description;
    string reporter, contact;

public:
    Item(int i, string n, string c, string co,
         string l, string d, string des,
         string r, string ph);

    virtual ~Item();

    int getId() const;
    string getName() const;
    string getCategory() const;
    string getColor() const;
    string getLocation() const;
    string getDate() const;
    string getReporter() const;

    virtual string getType() const = 0;
    virtual void display() const;
    virtual void save(ofstream &file) const;
};

#endif

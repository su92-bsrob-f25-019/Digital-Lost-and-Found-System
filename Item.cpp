#include "Item.h"

Item::Item(int i, string n, string c, string co,
           string l, string d, string des,
           string r, string ph)
{
    id = i;
    name = n;
    category = c;
    color = co;
    location = l;
    date = d;
    description = des;
    reporter = r;
    contact = ph;
}

Item::~Item()
{
}

int Item::getId() const { return id; }
string Item::getName() const { return name; }
string Item::getCategory() const { return category; }
string Item::getColor() const { return color; }
string Item::getLocation() const { return location; }
string Item::getDate() const { return date; }
string Item::getReporter() const { return reporter; }

void Item::display() const
{
    cout << "\n-----------------------------";
    cout << "\nID: " << id;
    cout << "\nType: " << getType();
    cout << "\nName: " << name;
    cout << "\nCategory: " << category;
    cout << "\nColor: " << color;
    cout << "\nLocation: " << location;
    cout << "\nDate: " << date;
    cout << "\nDescription: " << description;
    cout << "\nReporter: " << reporter;
    cout << "\nContact: " << contact;
    cout << "\n-----------------------------\n";
}

void Item::save(ofstream &file) const
{
    file << id << "|" << getType() << "|"
         << name << "|" << category << "|"
         << color << "|" << location << "|"
         << date << "|" << description << "|"
         << reporter << "|" << contact << endl;
}

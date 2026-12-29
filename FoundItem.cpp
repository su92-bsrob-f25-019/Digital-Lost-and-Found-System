#include "FoundItem.h"

FoundItem::FoundItem(int i, string n, string c, string co,
                     string l, string d, string des,
                     string r, string ph)
    : Item(i, n, c, co, l, d, des, r, ph)
{
}

string FoundItem::getType() const
{
    return "FOUND";
}

void FoundItem::display() const
{
    cout << "\n[ FOUND ITEM ]";
    Item::display();
}

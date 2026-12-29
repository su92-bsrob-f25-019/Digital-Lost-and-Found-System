#include "LostItem.h"

LostItem::LostItem(int i, string n, string c, string co,
                   string l, string d, string des,
                   string r, string ph)
    : Item(i, n, c, co, l, d, des, r, ph)
{
}

string LostItem::getType() const
{
    return "LOST";
}

void LostItem::display() const
{
    cout << "\n[ LOST ITEM ]";
    Item::display();
}

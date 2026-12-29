#ifndef LOSTITEM_H
#define LOSTITEM_H

#include "Item.h"

class LostItem : public Item
{
public:
    LostItem(int i, string n, string c, string co,
             string l, string d, string des,
             string r, string ph);

    string getType() const;
    void display() const;
};

#endif

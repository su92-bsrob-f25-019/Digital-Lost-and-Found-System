#ifndef FOUNDITEM_H
#define FOUNDITEM_H

#include "Item.h"

class FoundItem : public Item
{
public:
    FoundItem(int i, string n, string c, string co,
              string l, string d, string des,
              string r, string ph);

    string getType() const;
    void display() const;
};

#endif

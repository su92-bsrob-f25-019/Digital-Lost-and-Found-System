#ifndef MATCHINGSYSTEM_H
#define MATCHINGSYSTEM_H

#include <vector>
#include <string>
#include "Item.h"
using namespace std;

class MatchingSystem
{
private:
    vector<Item*> &reports;
    string lower(string value) const;

public:
    MatchingSystem(vector<Item*> &itemReports);

    void searchCategory();
    void searchLocation();
    void matchItems();
};

#endif

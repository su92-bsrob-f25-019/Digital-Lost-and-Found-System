#ifndef LOSTFOUNDSYSTEM_H
#define LOSTFOUNDSYSTEM_H

#include <vector>
#include <string>
#include "Item.h"
#include "MatchingSystem.h"
using namespace std;

class LostFoundSystem
{
private:
    vector<Item*> reports;
    MatchingSystem matchingSystem;
    int nextID;

    void loadData();
    void saveData();
    string input(string message);

public:
    LostFoundSystem();
    ~LostFoundSystem();

    void addReport(bool lost);
    void showAll();
    void removeReport();
    void menu();
};

#endif

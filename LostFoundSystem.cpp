#include "LostFoundSystem.h"
#include "LostItem.h"
#include "FoundItem.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <limits>
using namespace std;

LostFoundSystem::LostFoundSystem()
    : matchingSystem(reports)
{
    nextID = 1;
    loadData();
}

LostFoundSystem::~LostFoundSystem()
{
    saveData();

    for (int i = 0; i < (int)reports.size(); i++)
        delete reports[i];

    reports.clear();
}

void LostFoundSystem::loadData()
{
    ifstream file("reports.txt");
    if (!file)
        return;

    string line;

    while (getline(file, line))
    {
        stringstream ss(line);
        string f[10];

        for (int i = 0; i < 10; i++)
        {
            if (!getline(ss, f[i], '|'))
                break;
        }

        // Every saved record must contain all ten fields.
        bool complete = true;
        for (int k = 0; k < 10; k++)
        {
            if (f[k].empty())
            {
                complete = false;
                break;
            }
        }
        if (!complete)
            continue;

        int id = atoi(f[0].c_str());
        Item *p = NULL;

        if (f[1] == "LOST")
        {
            p = new LostItem(id, f[2], f[3], f[4],
                             f[5], f[6], f[7], f[8], f[9]);
        }
        else if (f[1] == "FOUND")
        {
            p = new FoundItem(id, f[2], f[3], f[4],
                              f[5], f[6], f[7], f[8], f[9]);
        }

        if (p != NULL)
            reports.push_back(p);

        if (id >= nextID)
            nextID = id + 1;
    }

    file.close();
}

void LostFoundSystem::saveData()
{
    ofstream file("reports.txt");

    for (int i = 0; i < (int)reports.size(); i++)
        reports[i]->save(file);

    file.close();
}

string LostFoundSystem::input(string message)
{
    string value;
    cout << message;
    getline(cin, value);
    return value;
}

void LostFoundSystem::addReport(bool lost)
{
    string name, cat, color, loc, date, desc, reporter, phone;

    cout << "\n===== NEW ITEM REPORT =====\n";

    name = input("Item Name: ");
    cat = input("Category: ");
    color = input("Color: ");
    loc = input("Location: ");
    date = input("Date: ");
    desc = input("Description: ");
    reporter = input("Your Name: ");
    phone = input("Contact Number: ");

    Item *p;

    if (lost)
        p = new LostItem(nextID, name, cat, color, loc,
                         date, desc, reporter, phone);
    else
        p = new FoundItem(nextID, name, cat, color, loc,
                          date, desc, reporter, phone);

    reports.push_back(p);

    cout << "\nReport Added Successfully!";
    cout << "\nYour Report ID: " << nextID << endl;

    nextID++;
    saveData();
}

void LostFoundSystem::showAll()
{
    if (reports.empty())
    {
        cout << "\nNo Reports Available!\n";
        return;
    }

    for (int i = 0; i < (int)reports.size(); i++)
        reports[i]->display();
}

void LostFoundSystem::removeReport()
{
    int id;

    cout << "\nEnter Report ID: ";

    if (!(cin >> id))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "\nInvalid ID!\n";
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    for (int i = 0; i < (int)reports.size(); i++)
    {
        if (reports[i]->getId() == id)
        {
            delete reports[i];
            reports.erase(reports.begin() + i);
            saveData();

            cout << "\nReport Removed Successfully!\n";
            return;
        }
    }

    cout << "\nReport Not Found!\n";
}

void LostFoundSystem::menu()
{
    int choice = 0;

    do
    {
        cout << "\n================================";
        cout << "\n    DIGITAL LOST & FOUND SYSTEM";
        cout << "\n================================";
        cout << "\n1. Report Lost Item";
        cout << "\n2. Report Found Item";
        cout << "\n3. Search By Category";
        cout << "\n4. Search By Location";
        cout << "\n5. Match Lost & Found Items";
        cout << "\n6. View All Reports";
        cout << "\n7. Remove Report";
        cout << "\n8. Exit";
        cout << "\n================================";
        cout << "\nEnter Choice: ";

        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\nInvalid Input!\n";
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice)
        {
            case 1:
                addReport(true);
                break;
            case 2:
                addReport(false);
                break;
            case 3:
                matchingSystem.searchCategory();
                break;
            case 4:
                matchingSystem.searchLocation();
                break;
            case 5:
                matchingSystem.matchItems();
                break;
            case 6:
                showAll();
                break;
            case 7:
                removeReport();
                break;
            case 8:
                cout << "\nThank You For Using Our System!\n";
                break;
            default:
                cout << "\nInvalid Choice!\n";
        }

    } while (choice != 8);
}

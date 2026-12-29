#include "MatchingSystem.h"
#include <iostream>
#include <algorithm>
#include <cctype>
using namespace std;

MatchingSystem::MatchingSystem(vector<Item*> &itemReports)
    : reports(itemReports)
{
}

string MatchingSystem::lower(string value) const
{
    transform(value.begin(), value.end(), value.begin(),
              [](unsigned char ch) { return static_cast<char>(tolower(ch)); });
    return value;
}

void MatchingSystem::searchCategory()
{
    string category;
    bool found = false;

    cout << "\nEnter Category: ";
    getline(cin, category);

    for (int i = 0; i < (int)reports.size(); i++)
    {
        if (lower(reports[i]->getCategory()).find(lower(category))
            != string::npos)
        {
            reports[i]->display();
            found = true;
        }
    }

    if (!found)
        cout << "\nNo Matching Items Found!\n";
}

void MatchingSystem::searchLocation()
{
    string location;
    bool found = false;

    cout << "\nEnter Location: ";
    getline(cin, location);

    for (int i = 0; i < (int)reports.size(); i++)
    {
        if (lower(reports[i]->getLocation()).find(lower(location))
            != string::npos)
        {
            reports[i]->display();
            found = true;
        }
    }

    if (!found)
        cout << "\nNo Items Found At This Location!\n";
}

void MatchingSystem::matchItems()
{
    bool found = false;

    cout << "\n===== POSSIBLE MATCHES =====\n";

    for (int i = 0; i < (int)reports.size(); i++)
    {
        if (reports[i]->getType() != "LOST")
            continue;

        for (int j = 0; j < (int)reports.size(); j++)
        {
            if (reports[j]->getType() != "FOUND")
                continue;

            int score = 0;

            if (lower(reports[i]->getCategory()) ==
                lower(reports[j]->getCategory()))
                score += 35;

            if (lower(reports[i]->getName()) ==
                lower(reports[j]->getName()))
                score += 30;

            if (lower(reports[i]->getColor()) ==
                lower(reports[j]->getColor()))
                score += 15;

            if (lower(reports[i]->getLocation()) ==
                lower(reports[j]->getLocation()))
                score += 15;

            if (reports[i]->getDate() == reports[j]->getDate())
                score += 5;

            if (score >= 50)
            {
                found = true;

                cout << "\nMATCH FOUND!";
                cout << "\nMatching Score: " << score << "%";

                cout << "\n\nLOST REPORT:";
                reports[i]->display();

                cout << "\nFOUND REPORT:";
                reports[j]->display();

                cout << "\nPossible Owner: "
                     << reports[i]->getReporter();

                cout << "\nVerify ownership before returning item.\n";
            }
        }
    }

    if (!found)
        cout << "\nNo Possible Matches Found!\n";
}

// Purpose: Manager for Facility data, creates structs and organzies it via hashtable and basic vector.
// Author:  Elijah Ward, Member A
#ifndef FACILITYDATABASE_H
#define FACILITYDATABASE_H

#include <string>
#include <vector>
#include "Facility.h"
#include "hashtable.h"
#include "campusgraph.h"

struct FacilityLoadSummary {
    int accepted = 0;
    int rejected = 0;
};

class FacilityDatabase {
public:

FacilityDatabase(CampusGraph* g);

FacilityLoadSummary loadFacilities(const string& path);

Facility* findById(string id);

void searchByName(string in);

void searchByCategory(string in);

void displayAll();

void categoryReport();

int count() { return Facilities.size(); }

private:

    vector<Facility> Facilities;
    Hashtable table;

    CampusGraph* graph;

};

#endif
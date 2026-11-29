// Purpose: Program entry point. Reads the optional data directory, loads the data files
// in the required order, and runs the repeating final menu.
// Author: Members A, B and C

#include "campusgraph.h"
#include "departmenttree.h"
#include "FacilityDatabase.h"
#include "stringutil.h"

#include <iostream>
#include <string>
#include <cctype>

using namespace std;

// Prompt for a start building (spaces allowed) and run BFS reachability.
void runBfs(const CampusGraph& graph) {
    cout << "Start building: ";
    string name;
    getline(cin, name);
    graph.bfsReachable(name);
}

// Menu option 8: prompt for start and destination (spaces allowed), run shortest path.
void runShortestPath(const CampusGraph& graph) {
    string a, b;
    cout << "Start building: ";
    getline(cin, a);
    cout << "Destination building: ";
    getline(cin, b);
    graph.shortestPath(a, b);
}

// Menu option 9: add a department. No parent prompt when the tree is empty.
void runAddDepartment(DepartmentTree& tree) {
    cout << "Department name: ";
    string name;
    getline(cin, name);
    if (strutil::trim(name).empty()) {
        cout << "Error: department name cannot be blank." << endl;
        return;
    }
    string parent;
    if (!tree.empty()) {
        cout << "Parent department: ";
        getline(cin, parent);
        if (strutil::trim(parent).empty()) {
            cout << "Error: parent name cannot be blank." << endl;
            return;
        }
    }
    string err = tree.addDepartment(name, parent);
    if (err.empty()) cout << "Department '" << strutil::trim(name) << "' added." << endl;
    else cout << "Error: " << err << ". Tree unchanged." << endl;
}

// Menu option 10: search a department (spaces allowed).
void runSearchDepartment(const DepartmentTree& tree) {
    cout << "Department name: ";
    string name;
    getline(cin, name);
    tree.searchDepartment(name);
}

//Menu option 2: Search for a facility.
void runSearchFacilities(FacilityDatabase& f){
    cout << "Facility ID: ";
    string id;
    getline(cin, id);
    Facility* search = f.findById(id);

    if (search != nullptr){
        cout << search->id << " | " << search->name << " | " << search->building << " | " << search->catagory << endl;
    }
}

//Menu option 3: Print list of facilities searched by name
void runSearchByName(FacilityDatabase& f){
    cout << "Facility Name: ";
    string name;
    getline(cin, name);
    f.searchByName(name);
    return;
}

//Menu option 4: Print list of facilities searched by category
void runSearchByCategory(FacilityDatabase& f){
    cout << "Category Name: ";
    string category;
    getline(cin, category);
    f.searchByCategory(category);
    return;
}


int main(int argc, char* argv[]) {

    string dataDir;

    if (argc > 1){
        dataDir = argv[1];
    }
    else{
        dataDir = "data";
    }

    //After reading the optional data directory (argv[1], default "data"):
    CampusGraph graph;
    graph.loadBuildings(dataDir + "/buildings.txt");
    graph.loadConnections(dataDir + "/connections.txt");
    FacilityDatabase facilities(&graph);
    facilities.loadFacilities(dataDir + "/facilities.txt");
    DepartmentTree tree;
    tree.loadDepartments(dataDir + "/departments.txt");

    string selection = "-1";

    while(stoi(selection) != 0){

        cout << " Menu " << endl << "----------------------" << endl <<
        "1. View all facilities" << endl <<
        "2. Search facility by ID" << endl <<
        "3. Search facility by name" << endl <<
        "4. Search facility by category" << endl <<
        "5. View campus graph" << endl <<
        "6. Display graph counts and degrees" << endl <<
        "7. Find reachable buildings (BFS)" << endl <<
        "8. Find shortest path (BFS)" << endl <<
        "9. Add department" << endl <<
        "10. Search department" << endl <<
        "11. Display department hierarchy*" << endl <<
        "12. Preorder traversal**" << endl <<
        "13. Postorder traversal" << endl <<
        "14. Level-order traversal" << endl <<
        "15. Department statistics" << endl <<
        "16. Facility category report" << endl <<
        "17. Graph connectivity report" << endl <<
        "0. Exit" << endl << endl <<
        "Enter choice: ";


        if (!getline(cin, selection)) {
            break;
        }

        selection = strutil::trim(selection);

        //This had to become more robust to accept new menu options.
        //Checks if the selection is empty and has a maximum size of two. Then checks each character to make sure its a digit.
        bool valid = !selection.empty() && selection.size() <= 2;
        for (char c : selection){
            if (!isdigit(static_cast<unsigned char>(c))){
                valid = false;
            }
        }

        if (!valid){
            cout << "Invalid input: enter a number from 0 to 17." << endl;
            selection = "-1";
            continue;
        }


        //Menu Loop
        switch(stoi(selection)){
            case 1: facilities.displayAll(); break;
            case 2: runSearchFacilities(facilities); break;
            case 3: runSearchByName(facilities); break;
            case 4: runSearchByCategory(facilities); break;
            case 5: graph.displayGraph(); break;
            case 6: graph.displayCountsAndDegrees(); break;
            case 7: runBfs(graph); break;
            case 8: runShortestPath(graph); break;
            case 9: runAddDepartment(tree); break;
            case 10: runSearchDepartment(tree); break;
            case 11: tree.displayHierarchy(); break;
            case 12: tree.displayPreorder(); break;
            case 13: tree.displayPostorder(); break;
            case 14: tree.displayLevelOrder(); break;
            case 15: tree.displayStatistics(); break;
            case 16: facilities.categoryReport(); break;
            case 17: graph.connectivityReport(); break;
            case 0: break;
            default: cout << "Invalid input: enter a number from 0 to 17." << endl; break;
        }

    }

    cout << "Goodbye!" << endl;

}


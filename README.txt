CSCE 2110 - Project 2: Smart Campus Navigation and Facility Analytics System
[FINAL]

Team
-----
Elijah Ward - Member A: Facilities, Hash Table, ID Search, Name/Category Search, Category Report
Bradey Jacobs - Member B: Campus Graph, BFS Reachability, Shortest Path, Connectivity Report
Anthony Wink - Member C: Department Tree, Preorder Traversal

Purpose
--------
A console program that loads campus data from text files and
lets the user view and search facilities (by ID using a custom hash table),
explore building connections (undirected graph by BFS), and browse the academic
department hierarchy (general tree)

Building
--------
From the project root:

    g++ -std=c++11 -Wall -I./include src/*.cpp -o Program

OR run

  ./compile.sh

Running
-------
./Program             Automatically sets the data folder to 'data/'
./Program <folder>    Loads data from <folder>

Arguments are optional, files are loaded in order:
  - buildings.txt
  - connections.txt
  - facilities.txt
  - departments.txt

Warnings for rejected records and a load summary
for each file are printed before the menu appears.

Menu (Final)
----------------------
1. View all facilities
2. Search facility by ID
3. Search facility by name
4. Search facility by category
5. View campus graph
6. Display graph counts and degrees
7. Find reachable buildings (BFS)
8. Find shortest path (BFS)
9. Add department
10. Search department
11. Display department hierarchy*
12. Preorder traversal**
13. Postorder traversal
14. Level-order traversal
15. Department statistics
16. Facility category report
17. Graph connectivity report
0. Exit

Module Overview
---------------
Facility / FacilityDatabase   Loads and stores data from facilities.txt input using a Vector and a Hashtable for quick access.
Hashtable                     Custom written Hashtable for FacilityDatabase to use. Uses ID inputs to hash items.
CampusGraph                   Undirected campus graph (adjacency list). Loads buildings and connections, displays the graph, degrees, BFS reachability, shortest path, and the connectivity report.
DepartmentNode / Tree         
stringutil.h                  Quick utilities in order to clean inputs and match case insensitive requests.
main.cpp                      Loads all modules and loops a menu in order to let the user interact with all systems.

Hash Function
-------------
index = ((key[0] - 'A') * 1000 + three-digit number) % 256, computed on the trimmed, uppercase ID.
Example: F001 -> (5 * 1000 + 1) % 256 = 5001 % 256 = 137.
Invalid IDs (not F followed by exactly three digits) return -1 and are rejected.

Collision Strategy
------------------
Separate chaining. Each of the 256 buckets is a vector of facilities that grows as needed,
so the table never fills up and there is no maximum number of facilities.
Each accepted insertion into a nonempty bucket counts as one collision. Duplicate IDs are
rejected before insertion and never add to the count.
Example: in testdata/hash_edge_cases, F257 (5257 % 256 = 137) collides with F001, giving Collisions: 1.

Graph Representation
--------------------
Adjacency list: vector<vector<int>> adj plus a parallel vector<string> names. A building's
vertex index is its position in buildings.txt. Each undirected connection is stored at both
endpoints, in insertion order, and counted once.

Directory Layout
----------------
include/            Header files (Facility.h, FacilityDatabase.h, hashtable.h, campusgraph.h, departmenttree.h, stringutil.h)
src/                Source files, including main.cpp
data/               The four instructor-provided input files (unchanged)
testdata/           Our own test data folders:
  hash_edge_cases/          facility IDs that collide in the hash table
  graph_edge_cases/     duplicate/reversed connections, CRLF, etc.
  graph_edge_cases/tree_edge_cases/    department rejection cases
  graph_edge_cases/tree_root_only/     root-only department tree
  category_case/        testing categoryReport case
  no_facilities/        comment-only facilities.txt (no facilities loaded)
  empty_test/           testing file loading 0 case
  graph_tie/            two equally short routes (A to D via B)
  graph_tie_swapped/    same graph, connection order swapped (A to D via C)
  graph_degree_tie/     four buildings tied for highest degree
tests/              Standalone module test drivers (not part of the main build)
README.txt          This file
design_document.txt Hash function, collision strategy, graph and tree design
test_results.txt    Recorded test cases and results
CONTRIBUTIONS.txt   Member responsibilities
compile.sh          Build script
.gitignore

CSCE 2110 - Project 2: Smart Campus Navigation and Facility Analytics System
[FINAL]

Github Link - https://github.com/elijah-ward06/CSCE-2110-Project-2-Smart-Campus-Navigation-and-Facility-Analytics-System-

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
DepartmentNode / Tree         General tree (vector of child pointers) loaded from departments.txt; add, search,
                              indented hierarchy, preorder, postorder, level-order (queue), statistics.
                              The destructor frees every node.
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

Department Tree
---------------
Structure: a general tree. Each DepartmentNode stores its name, a pointer to its parent, and a
vector of pointers to its children (kept in the order they were added), so a department can have
any number of sub-departments. DepartmentTree owns the root and keeps a department count.
Files: include/departmenttree.h, src/departmenttree.cpp

Loading departments.txt (format: DepartmentName|ParentName)
  - The first accepted record must use NONE as its parent and becomes the root.
  - Every other record's parent must already be loaded on an earlier line.
  - Rejected with a warning (filename, line number, reason): wrong field count, empty field,
    first record not using NONE, a second NONE (only one root), unknown parent, and duplicate
    names (case-insensitive, so "PHYSICS" after "Physics" is rejected).
  - Names are trimmed; matching ignores case but keeps internal spaces.

Menu options
   9  Add department     Asks for a name and a parent. If the tree is empty, it does not ask for
                         a parent and the new department becomes the root. Unknown parents and
                         duplicate names are rejected and the tree is unchanged. In memory only.
  10  Search department  Shows the name, parent (None for the root), number of direct children,
                         and depth (root = 0).
  11  Hierarchy          Preorder with 4 spaces of indentation per depth level.
  12  Preorder           Node first, then its children (recursive).
  13  Postorder          Children first, then the node (recursive).
  14  Level-order        Level by level, using a queue.
  15  Statistics         Total departments, leaf departments (no children), and tree height
                         (longest root-to-leaf path in edges). Empty tree: 0, 0, N/A.
  Siblings are always visited in the order they were added.

Sample data (data/departments.txt)
  Hierarchy (option 11):
    University
        College of Engineering
            Computer Science
            Electrical Engineering
        College of Science
            Mathematics
            Physics
  Preorder:    University, College of Engineering, Computer Science, Electrical Engineering,
               College of Science, Mathematics, Physics
  Postorder:   Computer Science, Electrical Engineering, College of Engineering, Mathematics,
               Physics, College of Science, University
  Level-order: University, College of Engineering, College of Science, Computer Science,
               Electrical Engineering, Mathematics, Physics
  Statistics:  7 departments, 4 leaves, height 2
  (The program prints each traversal one department per line.)

Memory: the destructor deletes every node (children before their parent), and copying the tree is
disabled so nothing is deleted twice. Valgrind reports no leaks.

Testing the tree by itself:
    g++ -std=c++11 -I./include src/departmenttree.cpp tests/tree_test_main.cpp -o tree_test
    ./tree_test testdata/tree_deep
  (commands: 6 add, 7 search, 8 hierarchy, 9 preorder, p postorder, l level-order, s stats, 0 exit)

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

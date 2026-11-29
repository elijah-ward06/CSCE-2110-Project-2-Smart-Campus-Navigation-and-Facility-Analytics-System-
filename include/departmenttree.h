// General tree for the academic department hierarchy. Loads departments.txt,
// adds departments from the menu, searches by name, displays the indented hierarchy
// runs preorder, postorder and level-order traversals, and reports statistics.

#ifndef DEPARTMENTTREE_H
#define DEPARTMENTTREE_H

#include <string>
#include <vector>

//One department. (general tree).
struct DepartmentNode {
    std::string name;
    DepartmentNode* parent = nullptr;
    std::vector<DepartmentNode*> children;   //insertion order

    explicit DepartmentNode(const std::string& n, DepartmentNode* p = nullptr)
    : name(n), parent(p) {}
};

//Accepted / rejected record counts reported after the file loads.
struct TreeLoadSummary {
    int accepted = 0;
    int rejected = 0;
};

class DepartmentTree {
public:
    DepartmentTree() = default;
    ~DepartmentTree();

    //The tree owns its nodes, so copying is disabled.
    DepartmentTree(const DepartmentTree&) = delete;
    DepartmentTree& operator=(const DepartmentTree&) = delete;

    //TREE-2: load departments.txt. Prints warnings and a load summary, returns counts.
    TreeLoadSummary loadDepartments(const std::string& path);

    //TREE-3: add a department. If the tree is empty, parentName is ignored and the new
    //department becomes the root. Returns "" on success, otherwise the error reason.
    std::string addDepartment(const std::string& name, const std::string& parentName);

    //TREE-4: search ignoring case; prints name, parent, child count, depth.
    void searchDepartment(const std::string& name) const;

    //TREE-5: preorder, one per line, four spaces of indentation per depth.
    void displayHierarchy() const;

    //TREE-6: preorder sequence without indentation.
    void displayPreorder() const;

    //TREE-7: postorder (children first, then the node), no indentation.
    void displayPostorder() const;

    //TREE-7: level-order (breadth-first, using a queue), no indentation.
    void displayLevelOrder() const;

    //TREE-8: total departments, leaf count, and height (N/A when empty).
    void displayStatistics() const;

    //Traversal lists of nodes (used by the displays above).
    std::vector<const DepartmentNode*> preorder() const;
    std::vector<const DepartmentNode*> postorder() const;
    std::vector<const DepartmentNode*> levelOrder() const;

    //Departments with no children (0 for an empty tree).
    int leafCount() const;

    //Maximum depth of any node; -1 for an empty tree, 0 for a root-only tree.
    int height() const;

    //Find a department ignoring case and outer whitespace. nullptr if missing.
    DepartmentNode* find(const std::string& name) const;

    //Edges from the root to node (root depth 0).
    static int depth(const DepartmentNode* node);

    bool empty() const { return root == nullptr; }
    int size() const { return count; }
    const DepartmentNode* getRoot() const { return root; }

private:
    DepartmentNode* root = nullptr;
    int count = 0;

    static DepartmentNode* findFrom(DepartmentNode* node, const std::string& name);
    static void preorderFrom(const DepartmentNode* node, std::vector<const DepartmentNode*>& out);
    static void postorderFrom(const DepartmentNode* node, std::vector<const DepartmentNode*>& out);
    static int heightFrom(const DepartmentNode* node);
    static void printSequence(const std::string& title, const std::vector<const DepartmentNode*>& nodes);
    static void destroy(DepartmentNode* node);
};

#endif

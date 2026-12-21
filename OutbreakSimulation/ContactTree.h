#ifndef CONTACTTREE_H
#define CONTACTTREE_H

#include <string>
#include <vector>
#include <iostream>
#include "GroupNode.h"
#include "Person.h"

// One level (depth) of a tree, read from config.txt
struct LevelInfo
{
    std::string name; // e.g. "Flat"
    int weight;       // exposure weight of this level
};

// One tree of the Contact Network (Residence, Work or School)
class ContactTree
{
private:
    char letter;                   // 'R', 'W' or 'S'
    GroupNode *root;               // single root of this tree (nullptr while empty)
    std::vector<LevelInfo> levels; // levels[d] describes depth d

    // ---- Linked list helpers (children lists) ----
    // Insert child into parent's children list at its sorted position and set child->parent
    void insertChildSorted(GroupNode *parent, GroupNode *child);
    // Remove child from its parent's children list (does not free it)
    void unlinkChild(GroupNode *child);
    // Find the GROUP child of parent with the given local name, nullptr if absent
    GroupNode *findChildByName(GroupNode *parent, const std::string &name) const;

    void preorder(GroupNode *node, std::vector<GroupNode *> &out) const;
    void postorderGroups(GroupNode *node, std::vector<GroupNode *> &out) const;
    void collectMembers(GroupNode *node, std::vector<Person *> &out) const;

    // Free node and all its descendants
    void destroy(GroupNode *node);

    static std::vector<std::string> splitPath(const std::string &groupId);

    void display(GroupNode *node) const;


public:
    explicit ContactTree(char letter);
    ~ContactTree();

    ContactTree(const ContactTree &) = delete;
    ContactTree &operator=(const ContactTree &) = delete;

    char getLetter() const;
    GroupNode *getRoot() const;

    void addLevel(const LevelInfo &level); // levels are added in depth order 0, 1, 2, ...
    const LevelInfo &getLevel(int depth) const;
    int leafDepth() const;                 // depth of the groups people are attached to

    GroupNode *insertGroupPath(const std::string &groupId); // creates missing ancestors, returns the group
    GroupNode *findGroup(const std::string &groupId) const; // nullptr if not found

    void attachPerson(Person *person, GroupNode *group); // new leaf at sorted position + counters
    void detachPerson(Person *person);                   // counters + unlink + free the leaf


    std::vector<Person *> members(GroupNode *group) const;  // people in the subtree of group, in pre-order
    GroupNode *nearestQuarantined(GroupNode *group) const;  // group or its nearest quarantined ancestor
    bool isCascade(GroupNode *group) const;                 // cascade rule (b)

    int exposure(const Person *person) const;

    std::vector<GroupNode *> preorder() const;        // all nodes (groups and people)
    std::vector<GroupNode *> postorderGroups() const; // groups only

    void write(std::ostream &out) const;
    void display() const;
};

#endif

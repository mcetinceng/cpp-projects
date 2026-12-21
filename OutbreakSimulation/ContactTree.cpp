#include "ContactTree.h"
#include <sstream>

ContactTree::ContactTree(char letter) : letter(letter), root(nullptr) {}

ContactTree::~ContactTree()
{
    destroy(root);
}

void ContactTree::destroy(GroupNode *node)
{
    if (node == nullptr)
    {
        return;
    }
    
    GroupNode *child = node -> firstChild;
    while (child != nullptr)
    {
        GroupNode *next = child -> nextSibling;
        destroy(child);
        child = next;
    }
    delete node;
    
    
}


char ContactTree::getLetter() const { return letter; }
GroupNode *ContactTree::getRoot() const { return root; }

void ContactTree::addLevel(const LevelInfo &level) { levels.push_back(level); }
const LevelInfo &ContactTree::getLevel(int depth) const { return levels.at(depth); }
int ContactTree::leafDepth() const { return (int)levels.size() - 1; }

std::vector<std::string> ContactTree::splitPath(const std::string &groupId)
{
    std::vector<std::string> parts;
    std::string path = groupId.substr(groupId.find(':') + 1);
    std::stringstream stream(path);
    std::string part;
    while (std::getline(stream, part, '/'))
        parts.push_back(part);
    return parts;
}


void ContactTree::insertChildSorted(GroupNode *parent, GroupNode *child)
{
    if (!parent || !child) return;
    if (child -> person != nullptr) //if child is a person
    {
        if (parent -> firstChild == nullptr || child -> person -> id <= parent -> firstChild -> person -> id)
        {
            child -> nextSibling = parent -> firstChild;
            parent -> firstChild = child;
        }
        else {
            GroupNode* prev = nullptr;
            GroupNode* cur = parent -> firstChild;
            while (cur != nullptr && cur -> person -> id < child -> person -> id)
            {
                prev = cur;
                cur = cur -> nextSibling;
            }
            prev -> nextSibling = child;
            child -> nextSibling = cur;
        }
    }
    else{ //if child is not a person
        if (parent -> firstChild == nullptr || child -> name <= parent -> firstChild -> name)
        {
            child -> nextSibling = parent -> firstChild;
            parent -> firstChild = child;
        }
        else {
            GroupNode* prev = nullptr;
            GroupNode* cur = parent -> firstChild;
            while (cur != nullptr && cur -> name < child -> name)
            {
                prev = cur;
                cur = cur -> nextSibling;
            }
            prev -> nextSibling = child;
            child -> nextSibling = cur;
        }
    }
    child -> parent = parent;
}

void ContactTree::unlinkChild(GroupNode *child)
{
    if (child == nullptr || child->parent == nullptr) return;
    GroupNode* prev = nullptr;
    GroupNode* cur = child -> parent -> firstChild;
    while (cur != nullptr && cur != child)
    {
        prev = cur;
        cur = cur -> nextSibling;
    }
    if (cur == nullptr)
    {
        return;
    }
    if (prev != nullptr)
    {
        prev -> nextSibling = cur -> nextSibling;
    }
    else {
        child -> parent -> firstChild = cur -> nextSibling;
    }

    child -> nextSibling = nullptr;
    child -> parent = nullptr;

    
}

GroupNode *ContactTree::findChildByName(GroupNode *parent, const std::string &name) const
{
    if (parent == nullptr || parent->firstChild == nullptr) return nullptr;
    if (parent->firstChild -> isPerson()) //if it is a leaf
    {
        return nullptr;
    }
    
    GroupNode* cur = parent -> firstChild;
    while (cur != nullptr && cur -> name != name)
    {
        cur = cur -> nextSibling;
    }
    if (cur == nullptr)
    {
        return nullptr;
    }
    return cur;

}


GroupNode *ContactTree::insertGroupPath(const std::string &groupId)
{
    std::vector<std::string> path = splitPath(groupId);
    std::string a = std::string(1, letter) + ":" + path[0];
    if (root == nullptr)
    {
        GroupNode* rootNode = new GroupNode(path[0], a, groupId[0], 0, nullptr, nullptr);
        root = rootNode;
    }
    else if (root->name != path[0])
    {
        std::cout << "[Network] " << "Tree " << letter << " already has a root" << std::endl;
        return nullptr;
    }
    GroupNode* parent = root;
    for (int i = 1; i < path.size(); i++)
    {
        GroupNode *child = findChildByName(parent, path[i]);
        if (child == nullptr)
        {
            child = new GroupNode(path[i], parent->groupId + "/" + path[i], letter, i, parent, nullptr);
            insertChildSorted(parent, child);
        }
        parent = child;
    }
    
    return parent;
}

GroupNode *ContactTree::findGroup(const std::string &groupId) const
{
    if (groupId.empty() || groupId[0] != letter || root == nullptr) return nullptr;
    
    if (groupId[0] != getLetter())
    {
        return nullptr;
    }
    std::vector<std::string> path = splitPath(groupId);
    if (path.empty()) return nullptr;
    GroupNode* traversalNode = root;
    for (int i = 0; i < path.size(); i++)
    {
        if (traversalNode == nullptr || traversalNode->name != path[i]) return nullptr;

        if (i+1 < path.size())
        {
            traversalNode = findChildByName(traversalNode, path[i+1]);
        }
        
        
    }
    return traversalNode;

}


void ContactTree::attachPerson(Person *person, GroupNode *group)
{
    if (person == nullptr || group == nullptr)
    {
        return;
    }
    if (group -> depth != leafDepth())
    {
        std::cout << "[Attach] " << "People can only join groups at depth " << leafDepth() << std::endl;
        return;
    }
    
    GroupNode* leaf = new GroupNode(person -> name, "#" + std::to_string(person -> id), letter, group -> depth + 1, group, person);
    insertChildSorted(group, leaf);
    person -> leaf[treeIndex(letter)] = leaf;

    GroupNode* cur = group;
    while (cur != nullptr)
    {
        cur -> count++;
        if (person -> status == INFECTED){
            cur -> inf++;
            if (person -> isFree())
            {
                cur -> freeInf++;
            }
        }
        cur = cur -> parent;
    }
    if (person -> status == INFECTED && person -> isAtHome() && letter == 'R') group -> quarInf++;

    

    
}

void ContactTree::detachPerson(Person *person)
{
    int idx = treeIndex(letter);
    if (person == nullptr || person -> leaf[idx] == nullptr)
        return;

    GroupNode *leaf = person -> leaf[idx];
    GroupNode *group = leaf -> parent;

    for (GroupNode *cur = group; cur != nullptr; cur = cur -> parent)
    {
        cur -> count--;
        if (person -> status == INFECTED)
        {
            cur -> inf--;
            if (person -> isFree())
                cur -> freeInf--;
        }
    }
    if (person -> status == INFECTED && person -> isAtHome() && letter == 'R')
        group -> quarInf--;

    unlinkChild(leaf);
    delete leaf;
    person -> leaf[idx] = nullptr;
    
}


void ContactTree::collectMembers(GroupNode *node, std::vector<Person *> &out) const
{
    if (node == nullptr)
    {
        return;
    }
    if (node -> isPerson())
    {
        out.push_back(node->person);
        return;
    }

    GroupNode *child = node -> firstChild;
    while (child != nullptr)
    {
        if (child -> isPerson())
        {
            out.push_back(child -> person);
        }
        else{
            collectMembers(child, out);
        }
        child = child -> nextSibling;        
    }
    
}

std::vector<Person *> ContactTree::members(GroupNode *group) const
{
    std::vector<Person *> out;
    if (group != nullptr)
        collectMembers(group, out);
    return out;
}

GroupNode *ContactTree::nearestQuarantined(GroupNode *group) const
{
    if (group == nullptr)
    {
        return nullptr;
    }
    
    if (group -> quarantined)
    {
        return group;
    }
    
    GroupNode* cur = group;
    while (cur != root)
    {
        if (cur -> quarantined)
        {
            return cur;
        }
        cur = cur -> parent;
    }

    if (root -> quarantined)
    {
        return root;
    }
    
    return nullptr;
}

bool ContactTree::isCascade(GroupNode *group) const
{
    if (group == nullptr || group -> firstChild == nullptr || group -> firstChild -> isPerson())
    {
        return false;
    }

    int childGroup = 0;
    int quarantinedGroups = 0;
    GroupNode* cur = group -> firstChild;
    while (cur != nullptr)
    {
        childGroup++;
        if (cur -> quarantined)
        {
            quarantinedGroups++;
        }
        cur = cur -> nextSibling;
    }
    
    if (childGroup / 2 < quarantinedGroups && childGroup > 0)
    {
        return true;
    }
    else{
        return false;
    }
    
}


int ContactTree::exposure(const Person *person) const
{
    if (person == nullptr || !person -> isEligible()) //if person does not exist or not healthy return 0
    {
        return 0;
    }
    GroupNode* leaf = person -> leaf[treeIndex(letter)];
    if (leaf == nullptr) //if person does not have a leaf on this tree return 0
    {
        return 0;
    }
    GroupNode* v1 = leaf -> parent; //first group of leaf
    GroupNode* start;
    int total = 0;
    int prev = 0;
    if (letter == 'R') 
    {
        //if tree is Residence; person get in touch with its home (free infected and quarantined infected)
        total = (getLevel(v1 -> depth).weight) * (v1 -> freeInf + v1 -> quarInf);
        if (person -> isAtHome()) //if person is at home, they cannot get in touch with other group's infected people.
        {
            return total;
        }
        //else they can contact with other group's infected people -not quarantined people-
        //also GROUP -> freeInf just counts free infected, not quarantined.
        //so in later step prev will be discard from parent group's freeInf
        prev = v1 -> freeInf;
        start = v1 -> parent;
        
    }
    else{ //if tree is Work or School:
        if (person -> isAtHome()) //tree does not have a home group, so if person is at home then they cannot see anybody.
        {
            return 0;
        }
        //in later step upper group's (firstly v1 -Team/Class-) infected people will be counted and added to the total and prev in appropriate way
        total = 0;
        prev = 0;
        start = v1;

    }
    
    GroupNode* v = start;
    while (v != nullptr) //upper group's free infected count loop
    {
        total += getLevel(v->depth).weight * (v -> freeInf - prev);
        prev = v -> freeInf;
        v = v -> parent;
    }
    
    return total;
}


void ContactTree::preorder(GroupNode *node, std::vector<GroupNode *> &out) const
{
    if (node == nullptr)
    {
        return;
    }
    
    out.push_back(node);
    
    GroupNode *child = node -> firstChild;
    while (child != nullptr)
    {
        preorder(child, out);
        child = child -> nextSibling;
    }
}

void ContactTree::postorderGroups(GroupNode *node, std::vector<GroupNode *> &out) const
{
    if (node == nullptr || node -> isPerson())
    {
        return;
    }

    GroupNode *child = node -> firstChild;
    while (child != nullptr)
    {
        postorderGroups(child, out);
        child = child -> nextSibling;
    }
    out.push_back(node);
    
}

std::vector<GroupNode *> ContactTree::preorder() const
{
    std::vector<GroupNode *> out;
    if (root)
        preorder(root, out);
    return out;
}
std::vector<GroupNode *> ContactTree::postorderGroups() const
{
    std::vector<GroupNode *> out;
    if (root)
        postorderGroups(root, out);
    return out;
}


void ContactTree::write(std::ostream &out) const
{
    std::vector<GroupNode *> nodes = preorder();
    for (size_t i = 0; i < nodes.size(); i++)
    {
        GroupNode *node = nodes[i];
        out << std::string(node->depth * 2, ' ');
        if (node->isPerson())
        {
            const Person *person = node->person;
            out << "#" << person->id << " " << person->name << " " << statusToString(person->status);
            if (person->isolated)
                out << " ISOLATED";
            else if (person->quarantineCount > 0)
                out << " HOME";
        }
        else
        {
            out << (node->depth == 0 ? node->groupId : node->name) << " count=" << node->count
                << " inf=" << node->inf << " freeInf=" << node->freeInf;
            if (letter == 'R' && node->depth == leafDepth())
                out << " quarInf=" << node->quarInf;
            if (node->quarantined)
                out << (node->manual ? " QUARANTINED (manual)" : " QUARANTINED");
        }
        out << '\n';
    }
}

void ContactTree::display() const
{
    std::cout << "[Tree " << letter << "]" << std::endl;
    if (root)
        display(root);
}

void ContactTree::display(GroupNode *node) const
{
    for (GroupNode *current = node; current; current = current->nextSibling)
    {
        std::cout << std::string(current->depth * 4, ' ');
        if (current->isPerson())
        {
            const Person *person = current->person;
            std::string color = person->isolated ? "\033[34m" : (person->quarantineCount > 0 ? "\033[33m" : "");
            if (person->status == INFECTED && person->isFree())
                color = "\033[31m";
            std::cout << color << "#" << person->id << " " << person->name << " " << statusToString(person->status)
                      << (person->isolated ? " ISOLATED" : (person->quarantineCount > 0 ? " HOME" : "")) << "\033[0m"
                      << std::endl;
        }
        else
        {
            std::cout << "[" << current->name << "] count=" << current->count << " inf=" << current->inf
                      << " freeInf=" << current->freeInf
                      << (current->quarantined ? (current->manual ? " QUARANTINED (manual)" : " QUARANTINED") : "")
                      << std::endl;
        }
        if (current->firstChild)
            display(current->firstChild);
    }
}

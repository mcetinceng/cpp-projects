#include "TriageAVL.h"
#include <queue>

TriageAVL::TriageAVL() : root(nullptr), rotations(0) {}

TriageAVL::~TriageAVL()
{
    destroy(root);
}

void TriageAVL::destroy(TriageNode *node)
{
    if (node == nullptr)
    {
        return;
    }

    destroy(node -> left);
    destroy(node -> right);
    delete node;
    
}

int TriageAVL::height(TriageNode *node) { return node ? node->height : 0; }
int TriageAVL::size(TriageNode *node) { return node ? node->size : 0; }

void TriageAVL::update(TriageNode *node)
{
    if (node == nullptr)
    {
        return;
    }
    if (height(node -> left) > height(node -> right))
    {
        node -> height = 1 + height(node -> left);
    }
    else{
        node -> height = 1 + height(node -> right);
    }
    
    node -> size = 1 + size(node->left) + size(node->right);
}

int TriageAVL::balance(TriageNode *node)
{
    if (node == nullptr)
    {
        return 0;
    }
    
    return height(node -> left) - height(node -> right);
}

bool TriageAVL::comesBefore(int risk1, int id1, int risk2, int id2)
{
    if (risk1 > risk2)
    {
        return true;
    }
    if (risk1 == risk2)
    {
        return id1 < id2;
    }
    
    return false;
}

TriageNode *TriageAVL::rotateRight(TriageNode *node)
{
    if (node == nullptr || node -> left == nullptr)
    {
        std::cout << "[Right Rotation] " << "Called on invalid node!" << std::endl;
        return nullptr;
    }
    TriageNode* right = node -> left -> right;
    TriageNode* rootNode = node -> left;
    node -> left -> right = node;
    node -> left = right;
    update(node);
    update(rootNode);
    rotations++;
    return rootNode;
}

TriageNode *TriageAVL::rotateLeft(TriageNode *node)
{
    if (node == nullptr || node -> right == nullptr)
    {
        std::cout << "[Left Rotation] " << "Called on invalid node!" << std::endl;
        return nullptr;
    }
    TriageNode* left = node -> right -> left;
    TriageNode* rootNode = node -> right;
    node -> right -> left = node;
    node -> right = left;
    update(node);
    update(rootNode);
    rotations++;

    return rootNode;
}

TriageNode *TriageAVL::rebalance(TriageNode *node)
{
    if (node == nullptr) return nullptr;
    update(node);
    if (balance(node) == 2)
    {
        if (balance(node -> left) >= 0)
        {
            return rotateRight(node);
        }
        else{
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }
    }
    if (balance(node) == -2)
    {
        if (balance(node -> right) <= 0)
        {
            return rotateLeft(node);
        }
        else{
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }
        
    }
    return node;
}

TriageNode *TriageAVL::insert(TriageNode *node, int risk, int personId, const std::string &name)
{
    if (node == nullptr)
        return new TriageNode(risk, personId, name);

    if (comesBefore(risk, personId, node -> risk, node -> personId))
        {node -> left = insert(node -> left, risk, personId, name);}
    else if (comesBefore(node -> risk, node -> personId, risk, personId))
        {node -> right = insert(node -> right, risk, personId, name);}
    else
        {return node;}

    return rebalance(node);
}

void TriageAVL::insert(int risk, int personId, const std::string &name)
{
    root = insert(root, risk, personId, name);
}

TriageNode *TriageAVL::remove(TriageNode *node, int risk, int personId)
{
    if (node == nullptr)
    {
        std::cout << "[Remove] " << "Key not found: " << personId << ":" << risk << std::endl;
        return nullptr;
    }
    if (comesBefore(risk, personId, node -> risk, node -> personId))
    {
        node -> left = remove(node -> left, risk, personId);
    }
    else if (comesBefore(node->risk, node->personId, risk, personId))
    {
        node -> right = remove(node -> right, risk, personId);
    }
    else
    {
        if (node -> left == nullptr || node -> right == nullptr)
        {
            TriageNode* child = nullptr;
            if (node -> left == nullptr && node -> right == nullptr)
            {
                child = nullptr;
            }
            else if (node -> left != nullptr && node -> right == nullptr)
            {
                child = node -> left;
            }
            else{
                child = node -> right;
            }
            
            delete node;
            return child;
        }

        TriageNode *pred = node -> left;
        while (pred -> right != nullptr)
            pred = pred -> right;

        node -> risk = pred -> risk;
        node -> personId = pred -> personId;
        node -> name = pred -> name;

        node -> left = remove(node -> left, pred -> risk, pred -> personId);
    }

    return rebalance(node);

}

void TriageAVL::remove(int risk, int personId)
{
    root = remove(root, risk, personId);
}

int TriageAVL::rank(int risk, int personId) const
{
    TriageNode *cur = root;
    int beforeCount = 0;

    while (cur != nullptr)
    {
        if (comesBefore(risk, personId, cur -> risk, cur -> personId))
        {
            cur = cur -> left;
        }
        else if (comesBefore(cur -> risk, cur -> personId, risk, personId))
        {
            beforeCount += size(cur -> left) + 1;
            cur = cur -> right;
        }
        else{
            return beforeCount + size(cur -> left) + 1;
        }
        
    }
    
    return -1;
}

const TriageNode *TriageAVL::kth(int k) const
{
    if (k < 1 ||k > size())
    {
        return nullptr;
    }
    TriageNode *cur = root;
    while (cur != nullptr)
    {
        int leftSize = size(cur->left);
        if (k <= leftSize)
        {
            cur = cur -> left;
        }
        else if (k == leftSize + 1)
        {
            return cur;
        }
        else{
            k -= (leftSize + 1);
            cur = cur -> right;
        }
    }
    
    return nullptr;
}

void TriageAVL::top(TriageNode *node, int k, std::vector<const TriageNode *> &out) const
{
    if (out.size() == k || node == nullptr || k <= 0)
    {
        return;
    }
    
    top(node -> left, k, out);
    if (out.size() < k)
    {
        out.push_back(node);
    }
    
    top(node -> right, k, out);
    
}

std::vector<const TriageNode *> TriageAVL::top(int k) const
{
    std::vector<const TriageNode *> out;
    top(root, k, out);
    return out;
}

std::vector<std::string> TriageAVL::levelOrderLines() const
{
    std::vector<std::string> lines;
    if (root == nullptr) return lines;
    std::queue<const TriageNode *> que;
    que.push(root);
    while (true)
    {
        int levelSize = que.size();
        std::string line;
        bool hasNextLine = false;
        for (int i = 0; i < levelSize; i++)
        {
            const TriageNode *cur = que.front();
            que.pop();
            if (i >= 1)
            {
                line += " ";
            }
            if (cur != nullptr)
            {
                line += cur -> name + ":" + std::to_string(cur -> risk);
                que.push(cur -> left);
                que.push(cur -> right);
                if (cur -> left != nullptr || cur -> right != nullptr)
                {
                    hasNextLine = true;
                }
            }
            if (cur == nullptr)
            {
                line += "NULL";
            }
        }
        lines.push_back(line);
        if (hasNextLine != true)
        {
            break;
        }
        
    }
    return lines;
    

}

int TriageAVL::height() const { return height(root); }
int TriageAVL::size() const { return size(root); }
long TriageAVL::rotationCount() const { return rotations; }
const TriageNode *TriageAVL::getRoot() const { return root; }

void TriageAVL::display() const
{
    std::cout << "[Triage Tree]" << std::endl;
    if (root)
        display(root, 0, 0);
}

void TriageAVL::display(TriageNode *current, int depth, int state) const
{
    if (current->left)
        display(current->left, depth + 1, 1);
    for (int i = 0; i < depth; i++)
        std::cout << "     ";
    if (state == 1)
        std::cout << "   ┌───";
    else if (state == 2)
        std::cout << "   └───";
    std::cout << "[" << current->name << ":" << current->risk << "] (h=" << current->height
              << ", s=" << current->size << ")" << std::endl;
    if (current->right)
        display(current->right, depth + 1, 2);
}

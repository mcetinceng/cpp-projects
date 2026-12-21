#include "Leaderboard.h"
#include <iostream>

Leaderboard::~Leaderboard() { clear(); }

void Leaderboard::insertSorted(Snake *s)
{
    RankNode* cur = head;
    RankNode* insertedSnake = new RankNode(s);
    RankNode* lastOne = nullptr;
    while (cur != nullptr && (cur -> snake -> getScore() > s -> getScore() || (cur -> snake -> getScore() == s -> getScore() && cur -> snake -> getId() < s -> getId())))
    {
        lastOne = cur;
        cur = cur -> next;
    }
    if (lastOne == nullptr)
    {
        insertedSnake -> next = head;
        head = insertedSnake;
    }
    else{
        insertedSnake -> next = cur;
        lastOne -> next = insertedSnake;
    }
    size++;
}

bool Leaderboard::remove(Snake *s)
{
    RankNode* cur = head;
    RankNode* lastNode = nullptr;
    while(cur != nullptr && cur->snake != s){
        lastNode = cur;
        cur = cur -> next;
    }
    if (cur == nullptr){return false;}
    
    if (cur -> snake == s)
    {
        if (lastNode == nullptr)
        {
            head = cur -> next;
            delete cur;
            cur = nullptr;
            size--;
            return true;
        }
        else{
            lastNode -> next = cur -> next;
            delete cur;
            cur = nullptr;
            lastNode = nullptr;
            size--;
            return true;
        }
        
    }
    return false;
}

void Leaderboard::reposition(Snake *s)
{
    remove(s);
    insertSorted(s);
}

void Leaderboard::clear()
{
    RankNode* cur = head;
    while(cur != nullptr){
        RankNode* nextNode = cur -> next;
        delete cur;
        cur = nextNode;
    }
    head = nullptr;
    size = 0;
}

void Leaderboard::print() const
{
    std::cout << "--- Leaderboard ---" << std::endl;
    if (!head)
    {
        std::cout << "No snakes in the arena." << std::endl;
        return;
    }
    int rank = 1;
    for (RankNode *cur = head; cur; cur = cur->next, ++rank)
    {
        std::cout << rank << ". " << cur->snake->getId()
                  << " score=" << cur->snake->getScore()
                  << " length=" << cur->snake->getLength() << std::endl;
    }
}

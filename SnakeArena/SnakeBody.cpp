#include "SnakeBody.h"

SnakeBody::~SnakeBody() { clear(); }

SnakeBody::SnakeBody(SnakeBody &&other) noexcept
    : head(nullptr), tail(nullptr), length(0)
{
    head = other.head;
    tail = other.tail;
    length = other.length;

    other.head = nullptr;
    other.tail = nullptr;
    other.length = 0;
}

SnakeBody &SnakeBody::operator=(SnakeBody &&other) noexcept
{
    if(this == &other){return *this;}
    if(length != 0){
        clear();
    }
    head = other.head;
    tail = other.tail;
    length = other.length;

    other.head = nullptr;
    other.tail = nullptr;
    other.length = 0;
    return *this;
}

bool SnakeBody::isEmpty() const
{
    return length == 0;
}

void SnakeBody::pushFront(int row, int col)
{
    Segment* newHead = new Segment(row, col);
    if(isEmpty()){
        head = newHead;
        tail = newHead;
        length++;
    }
    else{
        head -> prev = newHead;
        newHead -> next = head;
        head = newHead;
        length++;
    }

}

void SnakeBody::pushBack(int row, int col)
{
    Segment* newTail = new Segment(row, col);
    if(isEmpty()){
        head = newTail;
        tail = newTail;
        length++;
    }
    else{
        tail -> next = newTail;
        newTail -> prev = tail;
        tail = newTail;
        length++;
    }
}

bool SnakeBody::popBack(int &row, int &col)
{
    if(!isEmpty()){
        row = tail -> row;
        col = tail -> col;
        if(length == 1){
            delete tail;
            tail = nullptr;
            head = nullptr;
            length--;
            return true;
        }
        else{
            Segment* newTail = tail -> prev;
            delete tail;
            tail = newTail;
            newTail -> next = nullptr;
            length--;
            return true;
        }
    }
    return false;
}

void SnakeBody::reverse()
{
    if(length > 1){
        Segment *cur = head;
        while(cur != nullptr){
            Segment* nextNode = cur -> next;
            cur -> next = cur -> prev;
            cur -> prev = nextNode;
            cur = nextNode;
        }
    }
    Segment *temp = head; 
    head = tail; 
    tail = temp;
}

Segment *SnakeBody::findAt(int row, int col) const
{
    Segment* cur = head;
    while(cur != nullptr){
        if(cur -> row == row && cur -> col == col){return cur;}
        cur = cur -> next;
    }
    return nullptr;
}

SnakeBody SnakeBody::splitAt(int row, int col)
{
    SnakeBody cut; // returned by value -> moved, not copied

    Segment* tar = findAt(row, col);
    if(tar != nullptr){
        int counter = 1;
        Segment* cur = tar;
        while(cur -> next != nullptr){
            counter++;
            cur = cur -> next;
        }
        cut.head = tar;
        cut.tail = tail;
        cut.length = counter;
        if(tar != head){
            tail = tar -> prev;
            tail -> next = nullptr;
            tar -> prev = nullptr;
            length = length - counter;
        }
        else{
            tail = nullptr;
            head = nullptr;
            length = 0;
        }
    }
    return cut;
}

void SnakeBody::clear()
{
    Segment *cur = head;
    while(cur != nullptr){
        Segment *tempNode = cur -> next;
        delete cur;
        cur = tempNode;
    }
    length = 0;
    head = nullptr;
    tail = nullptr;
}

std::ostream &operator<<(std::ostream &os, const SnakeBody &b)
{
    for (Segment *cur = b.head; cur; cur = cur->getNext())
    {
        os << *cur;
        if (cur->getNext())
            os << " ";
    }
    return os;
}

#include "WagonStack.h"

const int WagonStack::DEFAULT_CAPACITY;

WagonStack::WagonStack()
    : data(nullptr), capacity(0), top(-1)
{
    capacity = DEFAULT_CAPACITY;
    data = new int[DEFAULT_CAPACITY];
}

WagonStack::~WagonStack()
{
    delete[] data;
}

WagonStack::WagonStack(const WagonStack &other)
    : data(nullptr), capacity(0), top(-1)
{
    capacity = other.capacity;
    data = new int[capacity];
    for (int i = 0; i <= other.top; i++)
    {
        data[i] = other.data[i];
        top++;
    }
}

WagonStack &WagonStack::operator=(const WagonStack &other)
{
    if (&other == this)
    {
        return *this;
    }
    
    delete[] data;
    top = -1;
    capacity = other.capacity;
    data = new int[capacity];
    for (int i = 0; i <= other.top; i++)
    {
        data[i] = other.data[i];
        top++;
    }
    return *this;
}

bool WagonStack::isEmpty() const
{
    return top == -1;
}

int WagonStack::size() const
{
    return top + 1;
}

void WagonStack::resize(int newCapacity)
{
    int* newArray = new int[newCapacity];
    for (int i = 0; i <= top; i++)
    {
        newArray[i] = data[i];
    }
    capacity = newCapacity;
    delete[] data;
    data = newArray;
    
}

void WagonStack::push(int wagon)
{
    if (top + 1 == capacity)
    {
        resize(2*capacity);
    }
    data[++top] = wagon;
    
}

bool WagonStack::pop(int &out)
{
    if (top != -1)
    {
        out = data[top];
        top--;
        return true;
    }
    
    return false;
}

bool WagonStack::peek(int &out) const
{
    if (top != -1)
    {
        out = data[top];
        return true;
    }
    return false;
}

int WagonStack::get(int i) const
{
    if (i <= top)
    {
        return data[i];
    }
    
    return 0;
}

int WagonStack::indexOf(int wagon) const
{
    for (int i = 0; i <= top; i++)
    {
        if (data[i] == wagon)
        {
            return i;
        }
        
    }
    
    return -1;
}

void WagonStack::clear()
{
    top = -1;
}

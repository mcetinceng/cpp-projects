#include "WagonQueue.h"

const int WagonQueue::DEFAULT_CAPACITY;

WagonQueue::WagonQueue()
    : data(nullptr), capacity(0), front(0), count(0)
{
    data = new int[DEFAULT_CAPACITY];
    capacity = DEFAULT_CAPACITY;
}

WagonQueue::~WagonQueue()
{
    delete[] data;
}

WagonQueue::WagonQueue(const WagonQueue &other)
    : data(nullptr), capacity(0), front(0), count(0)
{
    capacity = other.capacity;
    data = new int[capacity];
    for (int i = 0; i < other.count; i++)
    {
        data[i] = other.data[(other.front + i) % capacity];
        count++;
    }
    
}

WagonQueue &WagonQueue::operator=(const WagonQueue &other)
{
    if (&other == this)
    {
        return *this;
    }
    
    delete[] data;
    count = 0;
    capacity = other.capacity;
    data = new int[capacity];
    front = 0;
    for (int i = 0; i < other.count; i++)
    {
        data[i] = other.data[(other.front + i) % capacity];
        count++;
    }
    return *this;
}

bool WagonQueue::isEmpty() const
{
    return count == 0;
}

int WagonQueue::size() const
{
    return count;
}

void WagonQueue::resize(int newCapacity)
{
    int* newArray = new int[newCapacity];
    for (int i = 0; i < count; i++)
    {
        newArray[i] = data[(front + i) % capacity];
    }
    front = 0;
    capacity = newCapacity;
    delete[] data;
    data = newArray;
}

void WagonQueue::enqueue(int wagon)
{
    if (count == capacity)
    {
        resize(2*capacity);
    }
    data[(front + count) % capacity] = wagon;
    count++;
    
}

bool WagonQueue::dequeue(int &out)
{
    if (count == 0)
    {
        return false;
    }
    out = data[front];
    front = (front + 1) % capacity;
    count--;
    return true;
}

bool WagonQueue::peek(int &out) const
{
    if (count == 0)
    {
        return false;
    }
    out = data[front];
    return true;
}

int WagonQueue::get(int i) const
{
    int index = (front + i) % capacity;
    return data[index];
}

int WagonQueue::indexOf(int wagon) const
{
    for (int i = 0; i < count; i++)
    {
        if (data[(front + i) % capacity] == wagon)
        {
            return i;
        }
        
    }
    
    return -1;
}

void WagonQueue::clear()
{
    count = 0;
    front = 0;
}

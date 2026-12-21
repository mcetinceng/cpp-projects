#include "Yard.h"
#include <iostream>

// ---------------------------------------------------------------- track names

std::string trackName(int track)
{
    if (track == TRACK_A)
        return "A";
    if (track == TRACK_D)
        return "D";
    if (track == TRACK_L)
        return "L";
    return "S" + std::to_string(track);
}

bool parseTrack(const std::string &name, int &track)
{
    if (name == "A")
        track = TRACK_A;
    else if (name == "D")
        track = TRACK_D;
    else if (name == "L")
        track = TRACK_L;
    else
    {
        if (name.size() < 2 || name.size() > 5 || name[0] != 'S' || name[1] == '0')
            return false;
        int number = 0;
        for (std::string::size_type i = 1; i < name.size(); ++i)
        {
            if (name[i] < '0' || name[i] > '9')
                return false;
            number = number * 10 + (name[i] - '0');
        }
        track = number;
    }
    return true;
}

// ---------------------------------------------------------------- Yard

Yard::Yard(int _numSidings, int _sidingCapacity, int _loopCapacity)
    : sidings(nullptr), numSidings(_numSidings), sidingCapacity(_sidingCapacity),
      loopCapacity(_loopCapacity), trainSize(0), departed(0), moves(0)
{
    sidings = new WagonStack[numSidings];
}

Yard::~Yard()
{
    delete[] sidings;
}

Yard::Yard(const Yard &other)
    : sidings(nullptr), numSidings(0), sidingCapacity(0), loopCapacity(0),
      trainSize(0), departed(0), moves(0)
{
    if (other.sidings == nullptr)
    {
        this -> sidings = nullptr;
    }
    else{
        sidings = new WagonStack[other.numSidings];
        int i = 0;
        while(i < other.numSidings){
            sidings[i] = other.sidings[i];
            i++;
        }
        numSidings = other.numSidings;
        sidingCapacity = other.sidingCapacity;
        loopCapacity = other.loopCapacity;
        loop = other.loop;
        arrival = other.arrival;
        trainSize = other.trainSize;
        departed = other.departed;
        moves = other.moves;
    }
}

Yard &Yard::operator=(const Yard &other)
{
    if (&other == this)
    {
        return *this;
    }
    if (other.sidings == nullptr)
    {
        delete[] sidings;
        loop.clear();
        arrival.clear();
        sidings = nullptr;
        numSidings = 0;
        sidingCapacity = 0;
        loopCapacity = 0;
        trainSize = 0;
        departed = 0;
        moves = 0;
        return *this;
    }
    
    delete[] sidings;
    sidings = new WagonStack[other.numSidings];
    int i = 0;
    while(i < other.numSidings){
        sidings[i] = other.sidings[i];
        i++;
    }
    numSidings = other.numSidings;
    sidingCapacity = other.sidingCapacity;
    loopCapacity = other.loopCapacity;
    loop = other.loop;
    arrival = other.arrival;
    trainSize = other.trainSize;
    departed = other.departed;
    moves = other.moves;
    return *this;
}

bool Yard::hasTrack(int track) const
{
    if (sidings == nullptr)
    {
        return false;
    }
    
    if (track == -1 || track == 0) // Track A and Track D are 0 and -1 and available on every Yard
    {
        return true;
    }
    else if (track == -2) // Track L is -2
    {
        if (loopCapacity > 0)
        {
            return true;
        }
        return false;
    }
    else if (track >= 1 && track <= numSidings){
        return true;
    }
    return false;
}

bool Yard::isIdle() const
{
    if (!arrival.isEmpty())
    {
        return false;
    }
    
    int i = 0;
    while (i < numSidings)
    {
        if (!sidings[i].isEmpty())
        {
            return false;
        }
        
        i++;
    }
    if (!loop.isEmpty())
    {
        return false;
    }
    return true;
}

bool Yard::isAssembled() const
{
    if (trainSize > 0)
    {
        return departed == trainSize;
    }
    
    return false;
}

void Yard::loadTrain(const int *wagons, int n)
{
    for (int i = 0; i < n; i++)
    {
        arrival.enqueue(wagons[i]);
    }
    trainSize = n;
    departed = 0;
    moves = 0;

}
bool Yard::movable(int track, int &wagon) const
{
    if (sidings == nullptr) return false;
    if (track >= 1 && track <= numSidings)
    {
        return sidings[track - 1].peek(wagon);
    }
    
    if (track == 0)
    {
        return arrival.peek(wagon);
    }
    if (track == -2)
    {
        return loop.peek(wagon);
    }
    
    return false;
}

MoveResult Yard::check(int from, int to) const
{
    int wagon = 0;
    if (!hasTrack(from) || !hasTrack(to))
    {
        return NO_SUCH_TRACK;
    }
    if (from == -1 || to == 0 || from == to)
    {
        return ILLEGAL_MOVE;
    }
    if (from >= -2 && from <= numSidings){
        if (from == -2)
        {
            if (loop.size() == 0)
            {
                return SOURCE_EMPTY;
            }
            loop.peek(wagon);
        }
        else if(from == 0){
            if (arrival.isEmpty())
            {
                return SOURCE_EMPTY;
            }
            arrival.peek(wagon);
        }
        else{
            if (sidings[from-1].isEmpty())
            {
                return SOURCE_EMPTY;
            }
            sidings[from-1].peek(wagon);
        }
    }
    if (to == -1){
        if (nextWagon() != wagon)
        {
            return WRONG_WAGON;
        }
    }
    if (to == -2 || (to >= 1 && to <= numSidings))
    {
        if (to == -2)
        {
            if (loop.size() == loopCapacity)
            {
                return TARGET_FULL;
            }
        }
        else{
            if (sidings[to-1].size() == sidingCapacity)
            {
                return TARGET_FULL;
            }
        }
    }
    return MOVE_OK;
}

MoveResult Yard::move(int from, int to)
{
    if (check(from, to) != MOVE_OK)
    {
        return check(from, to);
    }
    int wagon = 0;
    if (from == -2) //from loop to departure or sidings
    {
        loop.dequeue(wagon);
        if (to == -1)
        {
            departed++;
            moves++;
            return MOVE_OK;
        }
        else{
            sidings[to-1].push(wagon);
            moves++;
            return MOVE_OK;
        }
    }
    else if (from == 0) //from arrival to loop or departure or sidings
    {
        arrival.dequeue(wagon);
        if (to == -2)
        {
            loop.enqueue(wagon);
            moves++;
            return MOVE_OK;
        }
        else if (to == -1)
        {
            departed++;
            moves++;
            return MOVE_OK;
        }
        else{
            sidings[to-1].push(wagon);
            moves++;
            return MOVE_OK;
        }
    }
    else{ //from sidings to loop or departure or sidings
        sidings[from-1].pop(wagon);
        if (to == -2)
        {
            loop.enqueue(wagon);
            moves++;
            return MOVE_OK;
        }
        else if (to == -1)
        {
            departed++;
            moves++;
            return MOVE_OK;
        }
        else{
            sidings[to-1].push(wagon);
            moves++;
            return MOVE_OK;
        }
    }
}

void Yard::print() const
{
    std::cout << "--- Yard: " << departed << " of " << trainSize << " departed, " << moves
              << " move(s) ---" << std::endl;
    std::cout << "A:";
    for (int i = 0; i < arrival.size(); ++i)
        std::cout << " " << arrival.get(i);
    std::cout << std::endl;
    for (int s = 1; s <= numSidings; ++s)
    {
        std::cout << "S" << s << ":";
        for (int i = 0; i < sidings[s - 1].size(); ++i)
            std::cout << " " << sidings[s - 1].get(i);
        std::cout << std::endl;
    }
    if (loopCapacity > 0)
    {
        std::cout << "L:";
        for (int i = 0; i < loop.size(); ++i)
            std::cout << " " << loop.get(i);
        std::cout << std::endl;
    }
}

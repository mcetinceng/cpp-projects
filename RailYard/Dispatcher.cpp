#include "Dispatcher.h"
#include <iostream>
#include <sstream>

void Dispatcher::cmdYard(const std::string &args)
{
    std::istringstream ss(args);
    int k, c, q;
    ss >> k >> c >> q;
    yard = Yard(k, c, q);
    std::cout << "Yard built: " << k << " siding(s) of capacity " << c << ", loop capacity " << q << "." << std::endl;
}

void Dispatcher::cmdTrain(const std::string &args)
{
    if (!yard.isIdle())
    {
        std::cout << "Error: The yard is not empty." << std::endl;
        return;
    }
    std::istringstream ss(args);
    int n, wn;
    ss >> n;
    int* wagons = new int[n];
    for (int i = 0; i < n; i++)
    {
        ss >> wn;
        wagons[i] = wn;
    }
    yard.loadTrain(wagons, n);
    delete[] wagons;
    std::cout << "Train of " << n << " wagon(s) arrived." << std::endl;
    
}

void Dispatcher::cmdMove(const std::string &args)
{
    std::istringstream ss(args);
    std::string fromName, toName;
    ss >> fromName >> toName;
    int from = 0, to = 0;
    parseTrack(fromName, from);
    parseTrack(toName, to);

    int wagon = 0;
    yard.movable(from, wagon);
    MoveResult result = yard.move(from, to);
    switch (result)
    {
    case MOVE_OK:
        std::cout << "Moved "<< wagon << " from " << fromName << " to " << toName << "." << std::endl;
        if (yard.isAssembled())
        {
            std::cout << "Train assembled in " << yard.getMoves() <<" move(s)." << std::endl;
        }
        
        break;
    case NO_SUCH_TRACK:
        if (!yard.hasTrack(from))
        {
            std::cout << "Error: No track "<< fromName << "." << std::endl;
        }
        else{
            std::cout << "Error: No track "<< toName << "." << std::endl;
        }
        break;
    case ILLEGAL_MOVE:
        std::cout << "Error: Cannot move from "<< fromName << " to " << toName << "." << std::endl;
        break;
    case SOURCE_EMPTY:
        std::cout << "Error: " << fromName << " is empty." << std::endl;
        break;
    case WRONG_WAGON:
        std::cout << "Error: Wagon " << wagon << " cannot depart before wagon " << yard.getDeparted() + 1 << "." << std::endl;
        break;
    case TARGET_FULL:
        std::cout << "Error: " << toName << " is full." << std::endl;
        break;
    default:
        break;
    }
}

void Dispatcher::processCommand(const std::string &line)
{
    std::istringstream ss(line);
    std::string cmd;
    if (!(ss >> cmd))
        return;
    std::string args;
    std::getline(ss, args);

    if (cmd == "YARD")
    {
        cmdYard(args);
        return;
    }
    if (cmd != "TRAIN" && cmd != "MOVE" && cmd != "PRINT")
    {
        std::cout << "Error: Unknown command '" << cmd << "'." << std::endl;
        return;
    }
    if (!yard.isBuilt())
    {
        std::cout << "Error: No yard." << std::endl;
        return;
    }
    if (cmd == "TRAIN")
        cmdTrain(args);
    else if (cmd == "MOVE")
        cmdMove(args);
    else
        yard.print();
}

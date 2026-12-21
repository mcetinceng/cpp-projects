#include "Arena.h"
#include <iostream>
#include <sstream>
#include <cctype>

Arena::Arena() : firstSnake(nullptr), lastSnake(nullptr), tickCount(0) {}

Arena::~Arena()
{
    clearSnakes();
}



// ---------------------------------------------------------------- player list

Snake *Arena::findSnake(char id) const
{
    Snake *cur = firstSnake;
    while (cur != nullptr)
    {
        if (cur -> getId() == id && cur->isAlive())
        {
            return cur;
        }
        cur = cur -> getNext();
    }
    return nullptr;
}

void Arena::addSnake(Snake *s)
{
    s -> setNext(nullptr);
    if (firstSnake == nullptr)
    {
        firstSnake = s;
        lastSnake = s;
    }
    else{
        lastSnake -> setNext(s);
        lastSnake = lastSnake -> getNext();
    }
    
}

void Arena::clearSnakes()
{
    Snake *cur = firstSnake;
    Snake *temp;
    while (cur != nullptr)
    {
        temp = cur;
        cur = cur -> getNext();
        delete temp;
    }
    firstSnake = nullptr;
    lastSnake = nullptr;
    leaderboard.clear();
}

void Arena::removeDeadSnakes()
{
    Snake *cur = firstSnake;
    Snake *beforeCur = nullptr;
    while(cur != nullptr){
        if (!cur -> isAlive())
        {
            Snake *temp = cur;
            cur = cur -> getNext();
            if (beforeCur == nullptr)
            {
                firstSnake = cur;
            }
            else {
                beforeCur -> setNext(cur);
            }
            delete temp;
        }
        else {
            beforeCur = cur;
            cur = cur -> getNext();
        }
    }
    lastSnake = beforeCur;
}

void Arena::killSnake(Snake *s)
{
    std::cout << "Snake " << s -> getId() << " died with length " << s -> getLength() << " and score " << s -> getScore() << "." << std::endl;
    Segment *cur = s -> getBody().getHead();
    while (cur != nullptr)
    {
        int row = cur -> getRow();
        int col = cur -> getCol();
        board.set(row, col, FOOD_CELL);
        cur = cur -> getNext();
    }
    s -> setAlive(false);
    leaderboard.remove(s);
    
}

// ---------------------------------------------------------------- movement

void Arena::moveSnake(Snake *s)
{
    int nr;
    int nc;
    s -> Snake::getNextHeadPosition(nr, nc);
    if (!board.inBounds(nr, nc) || board.get(nr, nc) == WALL_CELL)
    {
        std::cout << "Snake " << s -> getId() << " hit a wall at (" << nr << "," << nc << ")." << std::endl;
        killSnake(s); 
    }
    else if (board.get(nr, nc) == EMPTY_CELL ||(s -> getBody().getTail()->getRow() == nr && s -> getBody().getTail()->getCol() == nc))
    {
        int oldHeadRow = s -> getBody().getHead() -> getRow();
        int oldHeadCol = s -> getBody().getHead() -> getCol();
        board.set(oldHeadRow, oldHeadCol, s -> getId() + 32);

        int tailRow;
        int tailCol;
        s -> getBody().popBack(tailRow, tailCol);
        board.set(tailRow, tailCol, EMPTY_CELL);

        s -> getBody().pushFront(nr, nc);
        board.set(nr, nc, s -> getId());
    }
    else if (board.get(nr, nc) == FOOD_CELL)
    {
        s -> getBody().pushFront(nr, nc);
        Direction dir = s -> getDirection();
        board.set(nr - rowDelta(dir), nc - colDelta(dir), s -> getId() + 32);
        board.set(nr, nc, s -> getId());
        s -> addScore(1);
        leaderboard.reposition(s);
        std::cout << "Snake " << s -> getId() << " ate food at (" << nr << "," << nc << ")." << std::endl;
    }
    
    else if (s -> getBody().findAt(nr, nc) != nullptr)
    {
        std::cout << "Snake " << s -> getId() << " bit itself at ("<< nr << "," << nc <<")." << std::endl;
        killSnake(s);
    }
    else if (board.get(nr, nc) >= 'a' && board.get(nr, nc) <= 'z'){
        Snake *T = findSnake(board.get(nr, nc) - 32);
        SnakeBody cut = T -> getBody().splitAt(nr, nc);
        
        Segment *cur = cut.getHead();
        while (cur != nullptr)
        {
            int row = cur -> getRow();
            int col = cur -> getCol();
            board.set(row, col, FOOD_CELL);
            cur = cur -> getNext();
        }

        std::cout << "Snake " << s -> getId() << " bit Snake " << T -> getId() << " at (" << nr << "," << nc << "). Snake " << T -> getId() << " lost " << cut.getLength() << " segment(s)." << std::endl;
        s -> getBody().pushFront(nr, nc);
        Direction dir = s -> getDirection();
        board.set(nr - rowDelta(dir), nc - colDelta(dir), s -> getId() + 32);
        board.set(nr, nc, s -> getId());

        s -> addScore(1);
        leaderboard.reposition(s);
        std::cout << "Snake " << s -> getId() << " ate food at (" << nr << "," << nc << ")." << std::endl;

    }
    else if (board.get(nr, nc) >= 'A' && board.get(nr, nc) <= 'Z'){
        Snake *T = findSnake(board.get(nr, nc));
        std::cout << "Snake " << s -> getId() << " and Snake " << T -> getId() << " collided head-on at (" << nr << "," << nc << ")." << std::endl;
        if (T -> getLength() > s -> getLength())
        {
            killSnake(s);
            
        }
        else if (T -> getLength() < s -> getLength())
        {
            killSnake(T);
            s -> getBody().pushFront(nr, nc);
            Direction dir = s -> getDirection();
            board.set(nr - rowDelta(dir), nc - colDelta(dir), s -> getId() + 32);
            board.set(nr, nc, s -> getId());
            s -> addScore(1);
            leaderboard.reposition(s);
            std::cout << "Snake " << s -> getId() << " ate food at (" << nr << "," << nc << ")." << std::endl;
        }
        else{
            killSnake(s);
            killSnake(T);
        }
    
    }
    
}

void Arena::tick()
{
    tickCount++;
    std::cout << "--- Tick " << tickCount << " ---" << std::endl;
    Snake *cur = firstSnake;
    while (cur != nullptr)
    {
        if (cur -> isAlive())
        {
            moveSnake(cur);
        }
        cur = cur -> getNext();
    }
    removeDeadSnakes();
}

// ---------------------------------------------------------------- commands

void Arena::cmdInitBoard(const std::string &args)
{
    std::istringstream ss(args);
    int r, c;
    ss >> r >> c;
    leaderboard.Leaderboard::clear();
    clearSnakes();
    board = Board(r, c);
    tickCount = 0;
    std::cout << "Board initialized with " << r << " rows and " << c << " columns." << std::endl;

}

void Arena::cmdWall(const std::string &args)
{
    std::istringstream ss(args);
    int r, c;
    ss >> r >> c;
    if (!board.inBounds(r, c) || board.get(r, c) != EMPTY_CELL)
    {
        std::cout << "Error: Cell (" << r << "," << c << ") is not available." << std::endl;
        return;
    }
    board.set(r, c, WALL_CELL);
    std::cout << "Wall placed at (" << r << "," << c << ")." << std::endl;
}

void Arena::cmdFood(const std::string &args)
{
    std::istringstream ss(args);
    int r, c;
    ss >> r >> c;
    if (!board.inBounds(r, c) || board.get(r, c) != EMPTY_CELL)
    {
        std::cout << "Error: Cell (" << r << "," << c << ") is not available." << std::endl;
        return;
    }
    board.set(r, c, FOOD_CELL);
    std::cout << "Food placed at (" << r << "," << c << ")." << std::endl;
}

void Arena::cmdSpawn(const std::string &args)
{
    std::istringstream ss(args);
    int r, c, len;
    std::string dirString;
    Direction dir;
    char id;
    ss >> id >> r >> c >> dirString >> len;
    parseDirection(dirString, dir);
    if(findSnake(id) != nullptr){
        std::cout << "Error: Snake " << id << " already exists." << std::endl;
        return;
    }
    if (!board.inBounds(r, c) || board.get(r, c) != EMPTY_CELL)
    {
        std::cout << "Error: Cannot spawn Snake " << id << " at (" << r << "," << c << ")." << std::endl;
        return;
    }


    for (int i = 0; i < len; i++)
    {
        int row = r + i*rowDelta(oppositeDirection(dir));
        int col = c + i*colDelta(oppositeDirection(dir));
        if (!board.inBounds(row, col) || board.get(row, col) != EMPTY_CELL)
        {
            std::cout << "Error: Cannot spawn Snake " << id << " at (" << r << "," << c << ")." << std::endl;
            return;
        }
    }
    Snake *newSnake = new Snake(id, dir);
    for (int j = 0; j < len; j++){
        int row = r + j*rowDelta(oppositeDirection(dir));
        int col = c + j*colDelta(oppositeDirection(dir));
        newSnake -> getBody().pushBack(row, col);
        if (j == 0)
        {
            board.set(row, col, id);
        }
        else{
            board.set(row, col, id + 32);
        }

    }
    
    addSnake(newSnake);
    leaderboard.insertSorted(newSnake);
    std::cout << "Snake " << id << " spawned at (" << r << "," << c << ") facing " << directionToString(dir) << " with length " << len << "." << std::endl;
}

void Arena::cmdTurn(const std::string &args)
{
    std::istringstream ss(args);
    char id;
    std::string dirString;
    Direction dir;
    ss >> id >> dirString;
    parseDirection(dirString, dir);
    if(findSnake(id) == nullptr){
        std::cout << "Error: Snake " << id << " not found." << std::endl;
        return;
    }
    
    if (!findSnake(id)->turn(dir))
    {
        std::cout << "Error: Snake " << id << " cannot turn back." << std::endl;
        return;
    }
    std::cout << "Snake " << id << " is now facing " << directionToString(dir) << "." << std::endl; 
}

void Arena::cmdReverse(const std::string &args)
{
    std::istringstream ss(args);
    char id;
    ss >> id;
    if(findSnake(id) == nullptr){
        std::cout << "Error: Snake " << id << " not found." << std::endl;
        return;
    }
    Snake *s = findSnake(id);
    int oldHeadRow = s -> getBody().getHead()->getRow();
    int oldHeadCol = s -> getBody().getHead()->getCol();
    s -> reverse();
    int headRow = s -> getBody().getHead()->getRow();
    int headCol = s -> getBody().getHead()->getCol();
    board.set(oldHeadRow, oldHeadCol, id + 32);
    board.set(headRow, headCol, id);

    std::cout << "Snake " << id << " reversed and is now facing " << directionToString(findSnake(id) -> getDirection()) << "." << std::endl;
}

void Arena::cmdTick(const std::string &args)
{
    std::istringstream ss(args);
    int t = 1;
    ss >> t;
    for (int i = 0; i < t; i++){
        tick();
    }
}

void Arena::printSnakes() const
{
    std::cout << "--- Snakes ---" << std::endl;
    if (!firstSnake)
    {
        std::cout << "No snakes in the arena." << std::endl;
        return;
    }
    for (Snake *cur = firstSnake; cur; cur = cur->getNext())
    {
        std::cout << cur->getId() << " " << directionToString(cur->getDirection())
                  << " length=" << cur->getLength() << " score=" << cur->getScore()
                  << ": " << cur->getBody() << std::endl;
    }
}

void Arena::processCommand(const std::string &line)
{
    std::istringstream ss(line);
    std::string cmd;
    if (!(ss >> cmd))
        return;
    std::string args;
    std::getline(ss, args);

    if (cmd == "INIT_BOARD")
    {
        cmdInitBoard(args);
        return;
    }

    bool knownBoardCmd = cmd == "WALL" || cmd == "FOOD" || cmd == "SPAWN" || cmd == "TURN" ||
                         cmd == "REVERSE" || cmd == "TICK" || cmd == "PRINT_BOARD" ||
                         cmd == "PRINT_SNAKES" || cmd == "PRINT_LEADERBOARD";
    if (!knownBoardCmd)
    {
        std::cout << "Error: Unknown command '" << cmd << "'." << std::endl;
        return;
    }
    if (!board.isInitialized())
    {
        std::cout << "Error: Board not initialized." << std::endl;
        return;
    }

    if (cmd == "WALL")
        cmdWall(args);
    else if (cmd == "FOOD")
        cmdFood(args);
    else if (cmd == "SPAWN")
        cmdSpawn(args);
    else if (cmd == "TURN")
        cmdTurn(args);
    else if (cmd == "REVERSE")
        cmdReverse(args);
    else if (cmd == "TICK")
        cmdTick(args);
    else if (cmd == "PRINT_BOARD")
        board.print();
    else if (cmd == "PRINT_SNAKES")
        printSnakes();
    else if (cmd == "PRINT_LEADERBOARD")
        leaderboard.print();
}

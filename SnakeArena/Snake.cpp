#include "Snake.h"

Snake::Snake(char _id, Direction _direction)
    : id(_id), direction(_direction), score(0), alive(true), next(nullptr) {}

bool Snake::turn(Direction newDir)
{
    if(body.getLength() > 1){
        Segment* neck = body.getHead() -> getNext();
        int row = body.getHead() -> getRow() + rowDelta(newDir);
        int col = body.getHead() -> getCol() + colDelta(newDir);
        if(row == neck -> getRow() && col == neck -> getCol()){
            return false;
        }
        else{
            direction = newDir;
            return true;
        }
    }
    direction = newDir;
    return true;
}

void Snake::reverse()
{
    body.SnakeBody::reverse();
    if(body.getLength() <= 1){
        direction = oppositeDirection(direction);
        return;
    }
    Segment* neck = body.getHead() -> getNext();
    int rowDiff = neck -> getRow() - body.getHead() -> getRow();
    int colDiff = neck -> getCol() - body.getHead() -> getCol();
    if(rowDiff == -1){
        direction = Direction::DOWN;
    }
    else if (rowDiff == 1){
        direction = Direction::UP;
    }
    else if (colDiff == -1){
        direction = Direction::RIGHT;
    }
    else if (colDiff == 1){
        direction = Direction::LEFT;
    }
    
}

void Snake::getNextHeadPosition(int &row, int &col) const
{
    row = body.getHead() -> getRow() + rowDelta(direction);
    col = body.getHead() -> getCol() + colDelta(direction);
    
}

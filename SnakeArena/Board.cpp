#include "Board.h"
#include <iostream>

Board::Board() : rows(0), cols(0), cells(nullptr) {}

Board::Board(int _rows, int _cols) : rows(_rows), cols(_cols), cells(nullptr)
{
    cells = new char*[rows];
    for(int i = 0; i < rows; i++){
        cells[i] = new char[cols];

        for(int j = 0; j < cols; j++){
            cells[i][j] = EMPTY_CELL;
        }
    }
}

Board::~Board()
{
    if(cells != nullptr){
        for(int i = 0; i < rows; i++){
            delete[] cells[i];
        }
        delete[] cells;
        rows = 0;
        cols = 0;
        cells = nullptr;
    }
}

Board::Board(Board &&other) noexcept
    : rows(0), cols(0), cells(nullptr)
{
    rows = other.rows;
    cols = other.cols;
    cells = other.cells;

    other.rows = 0;
    other.cols = 0;
    other.cells = nullptr;

}

Board &Board::operator=(Board &&other) noexcept
{
    if(this == &other){return *this;}
    
    if(cells != nullptr){
        for(int i = 0; i < rows; i++){
            delete[] cells[i];
        }
        delete[] cells;
        rows = 0;
        cols = 0;
        cells = nullptr;
    }
    
    rows = other.rows;
    cols = other.cols;
    cells = other.cells;

    other.rows = 0;
    other.cols = 0;
    other.cells = nullptr;
    
    return *this;
}

bool Board::inBounds(int r, int c) const
{
    if(r < rows && c < cols && r >= 0 && c >= 0){return true;}
    return false;
}

char Board::get(int r, int c) const { return cells[r][c]; }

void Board::set(int r, int c, char ch) { cells[r][c] = ch; }

void Board::print() const
{
    std::cout << "--- Board " << rows << "x" << cols << " ---" << std::endl;
    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < cols; ++j)
            std::cout << cells[i][j];
        std::cout << std::endl;
    }
}

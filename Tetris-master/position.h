#pragma once

// Position class represents a single cell coordinate in the game grid
// Used to track the row and column positions of Tetris blocks
class Position
{
public:
    // Constructor - initializes position with row and column values
    Position(int row, int column);
    
    int row;     // Row coordinate (0-19, top to bottom)
    int column;  // Column coordinate (0-9, left to right)
};
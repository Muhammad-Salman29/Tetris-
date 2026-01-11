#pragma once
#include<vector>
#include<map>
#include"position.h"
#include"colors.h"
using namespace std;

// Block class represents a Tetris piece with rotation states
// Each block has 4 rotation states and can be drawn on the game grid
class Block
{
private:
    int cellsize;              // Size of each cell in pixels (default 45)
    int rotationState;         // Current rotation state (0-3)
    vector<Color> colors;      // Array of colors for different block types
    int rowOffset;             // Vertical offset from initial position
    int columnOffset;          // Horizontal offset from initial position
    
public:
    Block();                   // Constructor - initializes block properties
    void Draw(int offsetX, int offsetY);  // Renders the block at screen position
    void Move(int rows, int columns);    // Moves block by offset amount
    vector<Position> GetCellPositions(); // Returns current cell positions based on rotation
    void Rotate();             // Rotates block 90 degrees clockwise
    void UndoRotation();       // Reverts to previous rotation state
    
    int id;                    // Block type ID (1-7 for different Tetris pieces)
    map<int, vector<Position>> cells;  // Map of rotation state to cell positions
};



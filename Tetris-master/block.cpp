#include"block.h"

// Block Constructor - initializes a Tetris block with default properties
Block::Block()
{
    cellsize = 45;                    // Each grid cell is 45x45 pixels
    rotationState = 0;                // Start at first rotation state
    colors = GetCellColors();         // Load color palette
    rowOffset = 0;                    // No vertical offset initially
    columnOffset = 0;                 // No horizontal offset initially
}

// Draw - renders the block at specified screen position
// Parameters:
//   offsetX - horizontal screen position
//   offsetY - vertical screen position
void Block::Draw(int offsetX, int offsetY)
{
    // Get current cell positions based on rotation
    vector<Position> tiles = GetCellPositions();
    
    // Draw each cell of the block
    for(Position item: tiles)
    {
        DrawRectangle(
            item.column * cellsize + offsetX,
            item.row * cellsize + offsetY,
            cellsize - 1,
            cellsize - 1,
            colors[id]  // Use color based on block type
        );
    }
}

// Move - translates block by row and column offsets
// Parameters:
//   rows - number of rows to move (positive = down)
//   columns - number of columns to move (positive = right)
void Block::Move(int rows, int columns)
{
    rowOffset += rows;
    columnOffset += columns;
}

// GetCellPositions - returns all cell positions of current block in current rotation
// Applies row and column offsets to get final positions
vector<Position> Block::GetCellPositions()
{
    vector<Position> tiles = cells[rotationState];  // Get cells for current rotation
    vector<Position> movedTiles;
    
    // Apply row and column offsets to each cell
    for(Position item: tiles)
    {
        Position newPos = Position(item.row + rowOffset, item.column + columnOffset);
        movedTiles.push_back(newPos);
    }
    return movedTiles;
}

// Rotate - rotates block 90 degrees clockwise
// Cycles through rotation states (0->1->2->3->0)
void Block::Rotate()
{
    rotationState++;
    
    // Wrap around if we exceed number of rotation states
    if(rotationState == (int)cells.size())
    {
        rotationState = 0;
    }
}

// UndoRotation - reverts to previous rotation state
// Used when rotation check fails (e.g., collision)
void Block::UndoRotation()
{
    rotationState--;
    
    // Wrap around to last state if going below 0
    if(rotationState == -1)
    {
        rotationState = cells.size() - 1;
    }
}

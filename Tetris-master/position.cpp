#include"position.h"

// Position Constructor - initializes row and column coordinates
// Parameters:
//   row - the row position in the grid
//   column - the column position in the grid
Position::Position(int row, int column)
{
    this->row = row;              // Store row coordinate
    this->column = column;        // Store column coordinate
}
#pragma once

#include<vector>
#include"raylib.h"

using namespace std;

// Grid class manages the game play area
// It tracks which cells are filled, handles row clearing, and rendering
class Grid
{
    public:
    Grid();                              // Constructor - initializes empty grid
    int grid[20][10];                    // 2D array representing game grid (20 rows x 10 columns)
    void Initialize();                   // Resets grid to empty state
    void Print();                        // Debug function - prints grid to console
    void Draw();                         // Renders grid on screen
    bool IsCellOutside(int row,int column);  // Checks if position is outside grid bounds
    bool IsCellEmpty(int row, int column);   // Checks if cell is empty (0)
    int ClearFullRows();                 // Removes completed rows and returns count

    private:
    bool IsRowFull(int row);             // Checks if entire row is filled
    void ClearRow(int row);              // Removes single row and shifts down
    void MoveRowDown(int row , int numRows);  // Moves row down by specified amount
    
    int numRows, numCols, cellSize;      // Grid dimensions and cell pixel size
    vector<Color> colors;                // Color palette for cell rendering
};
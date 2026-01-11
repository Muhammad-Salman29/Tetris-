#include"grid.h"
#include<iostream>
#include "colors.h"
using namespace std;

// Grid Constructor - initializes grid dimensions and loads colors
Grid::Grid()
{
    numRows = 20;      // Standard Tetris grid height
    numCols = 10;      // Standard Tetris grid width
    cellSize = 45;     // Each cell is 45x45 pixels
    Initialize();      // Clear all grid cells
    colors = GetCellColors();  // Load color palette
};

// Initialize - resets all grid cells to empty (0)
void Grid::Initialize()         
{
    for(int row = 0; row < numRows; row++)
    {
        for(int col = 0; col < numCols; col++)
        {
            grid[row][col] = 0;  // 0 = empty cell
        }
    }
}

// Print - debug function to output grid state to console
void Grid::Print()
{
    for(int row = 0; row < numRows; row++)
    {
        for(int col = 0; col < numCols; col++)
        {
            cout << grid[row][col] << " ";
        }
        cout << endl;
    }
}

// Draw - renders the grid on screen
// Each cell is 45x45 pixels, colored based on its value (0=empty, 1-7=block colors)
void Grid::Draw()
{
    for(int row = 0; row < numRows; row++)
    {
        for(int column = 0; column < numCols; column++)
        {
            int cellValue = grid[row][column];
            
            // Draw rectangle for each cell at calculated screen position
            // Cell size is 45px minus 1px for border
            DrawRectangle(
                column * cellSize + 1,
                row * cellSize + 1,
                cellSize - 1,
                cellSize - 1,
                colors[cellValue]  // Color based on cell value
            );
        }
    }
}

// IsCellOutside - checks if position is within grid bounds
// Returns true if position is outside grid, false if inside
bool Grid::IsCellOutside(int row, int column)
{
    if(row >= 0 && row < numRows && column >= 0 && column < numCols)
    {
        return false;  // Within bounds
    }
    return true;  // Outside bounds
}

// IsCellEmpty - checks if a cell is empty (value = 0)
bool Grid::IsCellEmpty(int row, int column)
{
    if(grid[row][column] == 0)
    {
        return true;  // Cell is empty
    }
    return false;  // Cell is occupied
}

// ClearFullRows - detects and clears completed rows
// Removes full rows and moves upper rows down
// Returns number of rows cleared
int Grid::ClearFullRows()
{
    int completed = 0;  // Counter for cleared rows
    
    // Check rows from bottom to top
    for(int row = numRows - 1; row >= 0; row--)
    {
        if(IsRowFull(row))
        {
            ClearRow(row);  // Remove filled row
            completed++;
        }
        else if(completed > 0)
        {
            MoveRowDown(row, completed);  // Shift rows down if above cleared row
        }
    }
    return completed;
}

// IsRowFull - checks if all cells in a row are filled
bool Grid::IsRowFull(int row)
{
    for(int column = 0; column < numCols; column++)
    {
        if(grid[row][column] == 0)  // Found empty cell
        {
            return false;
        }
    }
    return true;  // All cells filled
}

// ClearRow - empties all cells in a row
void Grid::ClearRow(int row)
{
    for(int column = 0; column < numCols; column++)
    {
        grid[row][column] = 0;  // Set all cells to empty
    }
}

// MoveRowDown - shifts a row down by specified number of rows
// Used when clearing rows to shift upper rows downward
void Grid::MoveRowDown(int row, int numRows)
{
    for(int column = 0; column < numCols; column++)
    {
        grid[row + numRows][column] = grid[row][column];  // Move cell down
        grid[row][column] = 0;  // Clear original cell
    }
}

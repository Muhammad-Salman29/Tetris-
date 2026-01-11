#pragma once
#include "grid.h"
#include "blocks.cpp"
#include "scoremanager.h"

// Game class manages overall game state and logic
// Handles block movement, collision detection, scoring, and game loop
class Game
{
    public:
        Game();                          // Constructor - initializes game state
        ~Game();                         // Destructor - cleanup
        void Draw();                     // Renders game state
        void HandleInput();              // Processes player input
        void MoveBlockDown();            // Moves current block down one row
        
        bool gameOver;                   // Flag indicating if game has ended
        int score;                       // Current player score
        int highScore;                   // Highest score achieved (loaded from file)
        Music music;                     // Background music
        Sound gameOverSound;             // Sound effect for game over
        ScoreManager scoreManager;       // Manages high score file I/O

    private:
        void MoveBlockLeft();            // Moves block left if possible
        void MoveBlockRight();           // Moves block right if possible
        Block GetRandomBlock();          // Creates random Tetris piece
        vector<Block> GetAllBlocks();    // Returns all 7 block types
        
        vector<Block> blocks;            // Vector of all block types for random generation
        Block currentBlock;              // Block currently falling
        Block nextBlock;                 // Next block to spawn
        Grid grid;                       // Game grid tracking occupied cells
        Sound rotateSound, clearSound;   // Sound effects for rotation and line clear
        
        bool IsBlockOutside();           // Checks if block extends beyond grid
        void RotateBlock();              // Rotates current block
        void LockBlock();                // Fixes block in place on grid
        bool BlockFits();                // Checks if block can fit in current position
        void Reset();                    // Resets game for restart
        void UpdateScore(int LinesCleared, int moveDownPoints);  // Updates score
};
// ============================================
// GAME IMPLEMENTATION
// ============================================
// Game class manages game logic, block movement, collision detection,
// and scoring. It controls the main game loop and audio.

#include"game.h"
#include<random>

// Game Constructor - initializes game state and loads audio
Game::Game()
{
    grid = Grid();                         // Create empty game grid
    blocks = GetAllBlocks();               // Load all 7 Tetris block types
    currentBlock = GetRandomBlock();       // Spawn first random block
    nextBlock = GetRandomBlock();          // Spawn next block preview
    gameOver = false;                      // Game is active
    score = 0;                             // Initialize score
    
    // Load high score from file
    highScore = scoreManager.GetHighScore();
    
    // Initialize and load audio
    InitAudioDevice();
    music = LoadMusicStream("Sounds/Entrance.mp3");
    PlayMusicStream(music);
    rotateSound = LoadSound("Sounds/rotate.mp3");
    clearSound = LoadSound("Sounds/clear.mp3");
    gameOverSound = LoadSound("Sounds/gameover.mp3");
}

// Game Destructor - unloads audio resources
Game::~Game()
{
    UnloadSound(gameOverSound);
    UnloadSound(rotateSound);
    UnloadSound(clearSound);
    UnloadMusicStream(music);
    CloseAudioDevice();
}

// GetRandomBlock - returns a random block from available blocks
// Uses random selection and removes selected block to prevent duplicates
Block Game::GetRandomBlock()
{
    // Refill blocks array if empty
    if(blocks.empty())
    {
        blocks = GetAllBlocks();
    }
    
    // Select random block from available blocks
    int randomIndex = rand() % blocks.size();
    Block block = blocks[randomIndex];
    blocks.erase(blocks.begin() + randomIndex);  // Remove selected block
    return block;
}

// GetAllBlocks - returns vector of all 7 Tetris block types
vector<Block> Game::GetAllBlocks()
{
    return {IBlock(), JBlock(), LBlock(), OBlock(), SBlock(), TBlock(), ZBlock()};
}

// Draw - renders game grid, current block, and next block preview
void Game::Draw()
{
    grid.Draw();  // Render game grid
    currentBlock.Draw(1, 1);  // Draw falling block at grid position
    
    // Draw next block preview with position adjusted by block type
    switch(nextBlock.id)
    {
        case 3:  // I-block (straight line)
            nextBlock.Draw(445, 560);
            break;
        case 4:  // O-block (square)
            nextBlock.Draw(450, 540);
            break;
        default:  // All other blocks
            nextBlock.Draw(470, 540);
    }
}

// HandleInput - processes player keyboard input
void Game::HandleInput()
{
    int keyPressed = GetKeyPressed();
    
    // Check for restart key when game is over
    if(gameOver && keyPressed == KEY_R)
    {
        gameOver = false;
        Reset();  // Reset game state
    }  
    
    // Handle movement and rotation based on key pressed
    switch(keyPressed)
    {
        case KEY_LEFT:
            MoveBlockLeft();
            break;
        case KEY_RIGHT:
            MoveBlockRight();
            break;
        case KEY_DOWN:
            MoveBlockDown();
            UpdateScore(0, 1);  // Award 1 point for manual drop
            break;
        case KEY_UP:
            RotateBlock();
            break;
    }
}

// MoveBlockLeft - moves current block left if possible
// Reverts movement if collision detected
void Game::MoveBlockLeft()
{
    if(!gameOver)
    {
        currentBlock.Move(0, -1);  // Attempt left move
        
        // Check for collision and revert if necessary
        if(IsBlockOutside() || BlockFits() == false)
        {
            currentBlock.Move(0, 1);  // Revert movement
        }
    }
}

// MoveBlockRight - moves current block right if possible
// Reverts movement if collision detected
void Game::MoveBlockRight()
{
    if(!gameOver)
    {
        currentBlock.Move(0, 1);  // Attempt right move
        
        // Check for collision and revert if necessary
        if(IsBlockOutside() || BlockFits() == false)
        {
            currentBlock.Move(0, -1);  // Revert movement
        }
    }
}

// MoveBlockDown - moves current block down one row
// If collision detected, locks block in place and spawns new block
void Game::MoveBlockDown()
{
    if(!gameOver)
    {
        currentBlock.Move(1, 0);  // Attempt downward move
        
        // Check for collision at bottom
        if(IsBlockOutside() || BlockFits() == false)
        {
            currentBlock.Move(-1, 0);  // Revert movement
            LockBlock();  // Fix block in place
        }
    }
}

// IsBlockOutside - checks if any part of block extends outside grid bounds
bool Game::IsBlockOutside()
{
    vector<Position> tiles = currentBlock.GetCellPositions();
    for(Position item: tiles)
    {
        if(grid.IsCellOutside(item.row, item.column))
        {
            return true;  // Block exceeds boundaries
        }
    }
    return false;  // Block is within bounds
}

// RotateBlock - rotates current block 90 degrees clockwise
// Reverts rotation if block would extend outside bounds
void Game::RotateBlock()
{
    if(!gameOver)
    {
        currentBlock.Rotate();  // Attempt rotation
        
        // Check if rotated block is within bounds
        if(IsBlockOutside())
        {
            currentBlock.UndoRotation();  // Revert rotation
        }
        else
        {
            PlaySound(rotateSound);  // Play rotation sound effect
        }
    }
}

// LockBlock - fixes current block permanently in grid
// Spawns new block and checks for game over condition
void Game::LockBlock()
{
    // Place block cells in grid with block's ID
    vector<Position> tiles = currentBlock.GetCellPositions();
    for(Position item : tiles)
    {
        grid.grid[item.row][item.column] = currentBlock.id;
    }
    
    // Spawn next block as current block
    currentBlock = nextBlock;
    
    // Check if new block can fit (game over if not)
    if(BlockFits() == false)
    {
        gameOver = true;
        PlaySound(gameOverSound);  // Play game over sound
        
        // Check if current score beats high score and save if it does
        if(scoreManager.CheckAndUpdateHighScore(score))
        {
            highScore = score;  // Update displayed high score
        }
    }
    
    // Generate next block for preview
    nextBlock = GetRandomBlock();
    
    // Check for and clear completed rows
    int rowsCleared = grid.ClearFullRows();
    if(rowsCleared > 0)
    {
        PlaySound(clearSound);  // Play line clear sound
        UpdateScore(rowsCleared, 0);  // Award points for cleared lines
    }
}

// BlockFits - checks if current block collides with occupied cells
// Returns false if any block cell overlaps with filled grid cell
bool Game::BlockFits()
{
    vector<Position> tiles = currentBlock.GetCellPositions();
    for(Position item: tiles)
    {
        if(grid.IsCellEmpty(item.row, item.column) == false)
        {
            return false;  // Collision detected
        }
    }
    return true;  // No collision
}

// Reset - clears game state for restart
void Game::Reset()
{
    grid.Initialize();  // Clear grid
    blocks = GetAllBlocks();  // Reload block types
    currentBlock = GetRandomBlock();  // Spawn new block
    nextBlock = GetRandomBlock();  // Spawn preview block
    score = 0;  // Reset score
}

// UpdateScore - updates player score based on lines cleared or manual drops
// Scoring: 100 for 1 line, 300 for 2 lines, 500 for 3 lines
// Plus 1 point per manual drop
void Game::UpdateScore(int LinesCleared, int moveDownPoints)
{
    // Award points based on number of lines cleared
    switch(LinesCleared)
    {
        case 1:
            score += 100;
            break;
        case 2:
            score += 300;
            break;
        case 3:
            score += 500;
            break;
        default:
            break;
    }

    // Award points for manual downward moves (if game not over)
    if(!gameOver)                     
        score += moveDownPoints;
}

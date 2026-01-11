// ============================================
// TETRIS BLOCK DEFINITIONS
// ============================================
// This file defines all 7 Tetris block types with their rotation states
// Each block inherits from Block and defines its unique shape patterns

#include"block.h"
#include"position.h"

// ============================================
// L-BLOCK (Orange) - ID: 1
// ============================================
class LBlock : public Block
{
    public:
    LBlock()
    {
        id = 1;  // Block type identifier
        
        // Define 4 rotation states
        // Each state contains 4 Position objects representing the block's cells
        cells[0] = {Position(0,2), Position(1,0), Position(1,1), Position(1,2)};  // Rotation 0
        cells[1] = {Position(0,1), Position(1,1), Position(2,1), Position(2,2)};  // Rotation 90
        cells[2] = {Position(2,0), Position(1,0), Position(1,1), Position(1,2)};  // Rotation 180
        cells[3] = {Position(0,0), Position(0,1), Position(1,1), Position(2,1)};  // Rotation 270
        
        Move(0, 3);  // Offset from spawn position
    }
};

// ============================================
// J-BLOCK (Blue) - ID: 2
// ============================================
class JBlock : public Block
{
    public:
    JBlock()
    {
        id = 2;
        
        // Mirror of L-Block
        cells[0] = {Position(0,0), Position(1,0), Position(1,1), Position(1,2)};
        cells[1] = {Position(0,1), Position(0,2), Position(1,1), Position(2,1)};
        cells[2] = {Position(1,0), Position(1,1), Position(1,2), Position(2,2)};
        cells[3] = {Position(0,1), Position(1,1), Position(2,0), Position(2,1)};
        
        Move(0, 3);
    }
};

// ============================================
// I-BLOCK (Cyan) - ID: 3
// ============================================
class IBlock : public Block
{
    public:
    IBlock()
    {
        id = 3;
        
        // Straight line - only 2 unique rotations
        cells[0] = {Position(1,0), Position(1,1), Position(1,2), Position(1,3)};  // Horizontal
        cells[1] = {Position(0,2), Position(1,2), Position(2,2), Position(3,2)};  // Vertical
        cells[2] = {Position(2,0), Position(2,1), Position(2,2), Position(2,3)};  // Horizontal
        cells[3] = {Position(0,1), Position(1,1), Position(2,1), Position(3,1)};  // Vertical
        
        Move(-1, 3);
    }
};

// ============================================
// O-BLOCK (Yellow) - ID: 4
// ============================================
class OBlock : public Block
{
    public:
    OBlock()
    {
        id = 4;
        
        // Square - no rotation needed (all states identical)
        cells[0] = {Position(0,0), Position(0,1), Position(1,0), Position(1,1)};
        
        Move(0, 4);
    }
};

// ============================================
// S-BLOCK (Green) - ID: 5
// ============================================
class SBlock : public Block
{
    public:
    SBlock()
    {
        id = 5;
        
        // S-shaped pattern
        cells[0] = {Position(0,1), Position(0,2), Position(1,0), Position(1,1)};
        cells[1] = {Position(0,1), Position(1,1), Position(1,2), Position(2,2)};
        cells[2] = {Position(1,1), Position(1,2), Position(2,0), Position(2,1)};
        cells[3] = {Position(0,0), Position(1,0), Position(1,1), Position(2,1)};
        
        Move(0, 3);
    }
};

// ============================================
// T-BLOCK (Purple) - ID: 6
// ============================================
class TBlock : public Block
{
    public:
    TBlock()
    {
        id = 6;
        
        // T-shaped pattern
        cells[0] = {Position(0,1), Position(1,0), Position(1,1), Position(1,2)};
        cells[1] = {Position(0,1), Position(1,1), Position(1,2), Position(2,1)};
        cells[2] = {Position(1,0), Position(1,1), Position(1,2), Position(2,1)};
        cells[3] = {Position(0,1), Position(1,0), Position(1,1), Position(2,1)};
        
        Move(0, 3);
    }
};

// ============================================
// Z-BLOCK (Red) - ID: 7
// ============================================
class ZBlock : public Block
{
    public:
    ZBlock()
    {
        id = 7;
        
        // Z-shaped pattern (mirror of S-Block)
        cells[0] = {Position(0,0), Position(0,1), Position(1,1), Position(1,2)};
        cells[1] = {Position(0,2), Position(1,1), Position(1,2), Position(2,1)};
        cells[2] = {Position(1,0), Position(1,1), Position(2,1), Position(2,2)};
        cells[3] = {Position(0,1), Position(1,0), Position(1,1), Position(2,0)};
        
        Move(0, 3);
    }
};
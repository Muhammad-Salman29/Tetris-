// ============================================
// SCORE MANAGER IMPLEMENTATION
// ============================================
// Manages file I/O for persistent high score storage

#include "scoremanager.h"
#include <fstream>
#include <iostream>

using namespace std;

// Constructor - loads high score from file on initialization
ScoreManager::ScoreManager()
{
    LoadHighScore();
}

// LoadHighScore - reads high score from file
// If file doesn't exist, initializes high score to 0
void ScoreManager::LoadHighScore()
{
    ifstream file(scoreFile);  // Open file for reading
    
    if(file.is_open())  // File exists and opened successfully
    {
        file >> highScore;  // Read score from file
        file.close();       // Close file
    }
    else
    {
        // File doesn't exist yet - set high score to 0
        highScore = 0;
    }
}

// SaveHighScore - writes high score to file
// Creates file if it doesn't exist, overwrites if it does
void ScoreManager::SaveHighScore(int score)
{
    // Update internal high score
    if(score > highScore)
    {
        highScore = score;
    }
    
    // Write to file
    ofstream file(scoreFile);  // Open file for writing (creates if doesn't exist)
    
    if(file.is_open())
    {
        file << highScore;  // Write high score to file
        file.close();       // Close file
    }
}

// GetHighScore - returns the current highest score
int ScoreManager::GetHighScore()
{
    return highScore;
}

// CheckAndUpdateHighScore - checks if current score beats high score
// Updates file if new high score is achieved
// Returns true if new high score, false otherwise
bool ScoreManager::CheckAndUpdateHighScore(int score)
{
    if(score > highScore)
    {
        SaveHighScore(score);  // Save new high score
        return true;           // Indicate new high score achieved
    }
    return false;  // Score didn't beat high score
}

#pragma once
#include <string>
using namespace std;

// ScoreManager class handles file I/O for storing and retrieving highest score
class ScoreManager
{
private:
    int highScore;                      // Current highest score loaded from file
    const string scoreFile = "highscore.txt";  // File name for storing high score
    
public:
    ScoreManager();                     // Constructor - loads high score from file
    void LoadHighScore();               // Reads high score from file
    void SaveHighScore(int score);      // Writes high score to file
    int GetHighScore();                 // Returns current highest score
    bool CheckAndUpdateHighScore(int score);  // Returns true if new high score
};

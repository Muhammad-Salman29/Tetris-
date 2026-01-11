// ============================================
// TETRIS GAME - Main Entry Point
// ============================================
// This file contains the main game loop, menu system, and overall game flow

#include<iostream>
#include"raylib.h"           // Raylib graphics library
#include"game.h"             // Main game logic
#include"colors.h"           // Color definitions
#include"button.h"           // UI buttons
#include"animation.h"        // Menu animations
using namespace std;

// Global timer for managing game events
double lastUpdateTime = 0;

// EventTriggered - checks if enough time has passed since last event
// Used to control timing of block movements and other game events
bool EventTriggered(double interval)
{
    double currentTime = GetTime();  // Get current time in seconds
    
    // If interval has passed, update timer and return true
    if(currentTime - lastUpdateTime >= interval)
    {
        lastUpdateTime = currentTime;
        return true;
    }
    return false;
}

// Main - entry point for the Tetris game
int main()
{
    // ============ INITIALIZATION ============
    
    // Create game window (900x900 pixels)
    InitWindow(900, 900, "Tetris");     

    // Set target frame rate to 60 FPS
    SetTargetFPS(60);

    // Load custom font for game display
    Font font = LoadFontEx("Font/monogram.ttf", 64, 0, 0);

    // Create game object and initialize game logic
    Game game;

    // Create menu animation system
    MenuAnimation menuAnimation;
    
    // ============ BUTTON SETUP ============
    
    // Calculate centered button positions (window is 900x900)
    float buttonWidth = 200;
    float buttonHeight = 60;
    float centerX = (900 - buttonWidth) / 2;
    float startButtonY = 350;
    float exitButtonY = 450;
    
    // Create start and exit buttons for main menu
    Button startButton(centerX, startButtonY, buttonWidth, buttonHeight, "Start", 50);
    Button exitButton(centerX, exitButtonY, buttonWidth, buttonHeight, "Exit", 50);
    
    // Create mute button in top right corner
    Button muteButton(820, 10, 70, 50, "Mute", 16);
    
    // ============ GAME STATE ============
    
    bool gameStarted = false;  // Tracks if game is active (false = menu screen)
    bool isMuted = false;      // Tracks if music is muted

    // ============ MAIN GAME LOOP ============
    
    while(WindowShouldClose() == false)  // Loop until user closes window
    {
        // Update music stream to keep playing
        UpdateMusicStream(game.music);
        
        // ============ UPDATE PHASE ============
        
        // Update all button states (hover detection)
        startButton.Update();
        exitButton.Update();
        muteButton.Update();

        // ============ INPUT HANDLING ============
        
        // Check if Start button was clicked
        if(startButton.IsClicked())
        {
            gameStarted = true;  // Transition to game screen
        }
        
        // Check if Exit button was clicked
        if(exitButton.IsClicked())
        {
            break;  // Exit the game loop
        }
        
        // Check if Mute button was clicked
        if(muteButton.IsClicked())
        {
            isMuted = !isMuted;  // Toggle mute state
            
            // Set music volume accordingly
            if(isMuted)
            {
                SetMusicVolume(game.music, 0.0f);  // Mute music
            }
            else
            {
                SetMusicVolume(game.music, 1.0f);  // Unmute music
            }
        }

        // ============ RENDERING PHASE ============
        
        BeginDrawing();                    // Start drawing to screen
        ClearBackground(darkblue);         // Clear screen with dark blue background
        
        // ============ MENU SCREEN ============
        
        if(!gameStarted)
        {
            // Update menu animation effects
            menuAnimation.Update();
            
            // Draw falling blocks animation in background
            menuAnimation.DrawFallingBlocks();
            
            // Get current title pulse scale for animation
            float titleScale = menuAnimation.GetTitleScale();
            
            // Calculate centered pulsing title position
            Vector2 titlePos = {240, 100};
            Vector2 titleSize = MeasureTextEx(font, "TETRIS", 128, 8);
            Vector2 scaledPos = {
                titlePos.x + (titleSize.x * (1.0f - titleScale)) / 2,
                titlePos.y + (titleSize.y * (1.0f - titleScale)) / 2
            };
            
            // Draw animated TETRIS title
            DrawTextEx(font, "TETRIS", scaledPos, (int)(128 * titleScale), 8, WHITE);
            
            // Draw developer credits - centered and larger
            int headerWidth = MeasureText("Developer:", 28);
            DrawText("Developer:", (900 - headerWidth) / 2, 580, 28, WHITE);
            
            int dev1Width = MeasureText("Muhammad Salman", 22);
            DrawText("Muhammad Salman", (900 - dev1Width) / 2, 620, 22, lightblue);

            // Draw highest score on menu
            char highScoreText[50];
            sprintf(highScoreText, "Highest Score: %d", game.highScore);
            int highScoreWidth = MeasureText(highScoreText, 24);
            DrawText(highScoreText, (900 - highScoreWidth) / 2, 250, 24, yellow);
            
            // Draw menu buttons
            startButton.Draw();
            exitButton.Draw();
            muteButton.Draw();
        }
        // ============ GAME SCREEN ============
        
        else
        {
            // Handle player input during gameplay
            game.HandleInput();
            
            // Move block down at regular intervals
            if(EventTriggered(0.2))
            {
                game.MoveBlockDown();
            }

            // Draw game title
            DrawTextEx(font, "TETRIS", {570, 20}, 64, 4, WHITE); 

            // Draw Scoring System
            DrawTextEx(font, "SCORE", {590, 100}, 64, 4, WHITE);
            DrawRectangleRounded({578, 170, 190, 70}, 0.3, 6, lightblue);

            // Display current score
            char scoreText[10];
            sprintf(scoreText, "%d", game.score);
            Vector2 textSize = MeasureTextEx(font, scoreText, 64, 4);

            DrawTextEx(font, scoreText, {578 + (190 - textSize.x) / 2, 170}, 64, 4, WHITE);

            // Draw Highest Score Display
            DrawTextEx(font, "HIGHEST SCORE", {520, 260}, 48, 2, GOLD);
            DrawRectangleRounded({578, 320, 190, 70}, 0.3, 6, yellow);

            // Display highest score
            char highScoreText[10];
            sprintf(highScoreText, "%d", game.highScore);
            Vector2 highScoreSize = MeasureTextEx(font, highScoreText, 64, 4);

            DrawTextEx(font, highScoreText, {578 + (190 - highScoreSize.x) / 2, 320}, 64, 4, WHITE);

            // Draw "Next Block" preview area
            DrawTextEx(font, "NEXT", {610, 420}, 64, 4, WHITE);
            DrawRectangleRounded({570, 490, 200, 200}, 0.3, 6, lightblue);
            
            // Display game over message if applicable
            if(game.gameOver)
            {
                DrawTextEx(font, "GAME OVER!", {520, 700}, 64, 4, WHITE);
                DrawTextEx(font, "Press (R) to Restart.", {510, 770}, 32, 2, WHITE);
            }

            // Draw main game grid and blocks
            game.Draw();
            
            // Draw mute button during gameplay
            muteButton.Draw();
        }
        EndDrawing();  // Finish drawing to screen
    }

    // ============ CLEANUP ============
    
    // Close the game window
    CloseWindow();
    
    return 0;
}
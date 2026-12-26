#include "assets.h"
#include "globals.h"
#include "graphics.h"
#include "raylib.h"
#include "track.h"
#include "gameLogic.h"
#include <vector>

void update()
{
    switch (programState) {
        case menuState:
            if (IsKeyPressed(KEY_ENTER)) {
                programState = playingState;
                startTime = std::chrono::steady_clock::now() + std::chrono::milliseconds(trackSpacing);
            }
            break;
        case playingState: {
            if (std::chrono::steady_clock::now() > startTime + std::chrono::milliseconds(2000)){
                UpdateMusicStream(level1Music);
            }
            
            appendCircles();
            trackKeyPress();
            circleProcessing();
            
            break;
        }

        case endState:
            if (IsKeyPressed(KEY_ENTER)) {
                programState = menuState;
                // TODO 
            }
            break;
        }
    }

void draw()
{
    switch (programState) {
    case menuState:
        drawMenu();
        break;
    case playingState:
        CircleTextureType firstCircleTextureType= none;
        if (circles.size() > 0){
            firstCircleTextureType = circles[0].circleTextureType;
        }
        mainCircle.Draw(firstCircleTextureType);
        DrawText(TextFormat("SCORE: %d", score), 100, 100, 100, WHITE);
        for (auto& circle : circles) {
            circle.Draw();
        }
        break;
    case endState:
        drawEndScreen();
        break;
    }
}

int main()
{
    SetConfigFlags(FLAG_VSYNC_HINT);
    // InitWindow(1000, 1000, "Kitchen Rockstar");
    // InitWindow(2880, 1800, "Kitchen Rockstar");
    InitWindow(1920, 1080, "Kitchen Rockstar");
    //ToggleFullscreen();
    SetTargetFPS(60);
    HideCursor();

    InitAudioDevice();
    InitGraphics();
    mainCircle.x = screenSize.x / 2;
    mainCircle.y = screenSize.y - 200;
    loadImages();
    loadSounds();
    loadFonts();
    loadTrack();

    PlayMusicStream(level1Music);

    while (!WindowShouldClose()) {
        update();

        BeginDrawing();

        ClearBackground(BLACK);
        draw();

        EndDrawing();
    }

    unloadTrack();
    unloadFonts();
    unloadSounds();
    unloadImages();
    CloseAudioDevice();
    CloseWindow();

    return 0;
}

#include "assets.h"
#include "globals.h"
#include "graphics.h"
#include "raylib.h"
#include "track.h"
#include <vector>
using namespace std;


KeyboardKey getRandomKey()
{
    vector<KeyboardKey> keys = { KEY_Q, KEY_W, KEY_E };
    return keys[GetRandomValue(0, keys.size() - 1)];
}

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
        // counter++;

        // if (counter % 60 == 0) {
        //     if (counter < 600) {
        //         Circle a = { 100, 800, KEY_Q, 5 };
        //         circles.push_back(a);
        //     } else if (counter % 120 == 0) {
        //         Circle a = { 100, 800, getRandomKey(), 5 };
        //         circles.push_back(a);
        //     } else {
        //         Circle a = { 900, 800, getRandomKey(), -5 };
        //         circles.push_back(a);
        //     }
        // }

        //first ten once per second from left

        for (auto& circle : circles) {
            if ((circle.x + circle.r > mainCircle.x + mainCircle.r && circle.dX > 0) || (circle.x - circle.r < mainCircle.x - mainCircle.r && circle.dX < 0)) {
                circles.erase(circles.begin());
            }
            circle.Move();
        }

        int key1 = GetKeyPressed();
        if (key1 != 0) {
            bool IsIntercected = false;
            for (auto& circle : circles) {
                if (mainCircle.Intersect(circle) && circle.symbol == key1) {
                    score++;
                    IsIntercected = true;
                    circles.erase(circles.begin());
                }
            }
            if (!IsIntercected) {
                score--;
            }
        }

        checkForLateKeys();

        if (dtmsSince(startTime) > track[trackSize - 1].timestamp + trackSpacing) {
            // TODO
        }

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
        mainCircle.Draw();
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
    Circle b = { 100, 800, KEY_Q, 5 };
    circles.push_back(b);
    SetConfigFlags(FLAG_VSYNC_HINT);
    InitWindow(1000, 1000, "Kitchen Rockstar");
    SetTargetFPS(60);
    HideCursor();

    InitAudioDevice();
    InitGraphics();
    loadImages();
    loadSounds();
    loadFonts();
    loadTrack();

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

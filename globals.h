#ifndef GLOBALS_H
#define GLOBALS_H

#include <chrono>
#include <string>
#include <vector>

#include "raylib.h"

// Mechanics
inline std::chrono::steady_clock::time_point startTime;
inline constexpr long long reactionEpsilon = 120; // ms; 240ms in total, but 120ms on either end
inline constexpr long long forgivenessEpsilon = 48; // ms
inline constexpr long long trackSpacing = 3000; // ms; buffer on either end of the track
inline size_t score = 0, combo = 0, maxCombo = 0, misses = 0;

enum CircleType {
    left,
    right,
    parabolicalLeft,
    parabolicalRight
};

struct Pick {
    KeyboardKey key;
    long long timestamp;
    CircleType circleType = left;
};

struct Circle {
    int x;
    int y;
    KeyboardKey symbol;
    int dX;
    CircleType circleType;

    int r = 20;
    Color color = RED;
    bool intersectedWithMainCircle = false;

    int step = 1;
    void Draw()
    {
        DrawCircle(x, y, r, color);
        // DrawText(TextFormat("%c", symbol), x, y, 50, WHITE);
        DrawText(TextFormat("%c %d %d", symbol, x, y), x, y, 50, WHITE);
    }

    void Move()
    {
        x += step * dX;
        if (circleType == parabolicalLeft || circleType == parabolicalRight){
            y = calculateParabolicY();
        }
    }

    int calculateParabolicY()
    {
        int x0 = 900;
        if (circleType == parabolicalRight){
            x0 = 900;
        }
        else if(circleType == parabolicalLeft){
            x0 = 100;
        } 
        int x1 = 500;
        int yMax = -500;
        double left = std::min(x0, x1);
        double right = std::max(x0, x1);
        double span = right - left;
        if (span == 0.0) return 0.0;

        double a = (-4.0 * yMax) / (span * span);
        return a * (x - x0) * (x - x1) + 800;
    }
};

inline std::vector<Circle> circles;

struct MainCircle {
    int x = 500;
    int y = 800;
    int r = 50;
    void Draw()
    {
        DrawCircleLines(x, y, r, GREEN);
    }

    bool Intersect(Circle circle){
        return circle.x - circle.r >= x - r && circle.x + circle.r <= x + r && circle.y - circle.r >= y - r && circle.y + circle.r <= y + r;
    }
};

inline MainCircle mainCircle = {};

inline const size_t track1Size = 88;
inline Pick track1[track1Size] = {
    { KEY_Q, 0, parabolicalLeft }, { KEY_W, 409, parabolicalRight }, { KEY_E, 818, right }, { KEY_E, 1227, right }, { KEY_Q, 1909 }, { KEY_Q, 2182 }, { KEY_W, 2591 }, { KEY_W, 2864 }, { KEY_E, 3272 }, { KEY_E, 3545 }, { KEY_E, 4091 }, { KEY_Q, 4909 }, { KEY_Q, 5182 }, { KEY_W, 5591 }, { KEY_W, 5864 }, { KEY_E, 6273 }, { KEY_E, 6546 }, { KEY_E, 6955 }, { KEY_E, 7364 }, { KEY_W, 7773 }, { KEY_Q, 8045 }, { KEY_Q, 8182 }, { KEY_Q, 8318 }, { KEY_W, 8591 }, { KEY_W, 8727 }, { KEY_W, 8864 }, { KEY_E, 9136 }, { KEY_E, 9273 }, { KEY_E, 9409 }, { KEY_E, 9682 }, { KEY_Q, 10364 }, { KEY_Q, 10500 }, { KEY_Q, 10636 }, { KEY_W, 10909 }, { KEY_W, 11045 }, { KEY_W, 11181 }, { KEY_E, 11454 }, { KEY_E, 11590 }, { KEY_E, 11727 }, { KEY_E, 12000 }, { KEY_Q, 12818 }, { KEY_Q, 12955 }, { KEY_Q, 13091 }, { KEY_W, 13364 }, { KEY_W, 13500 }, { KEY_W, 13637 }, { KEY_E, 13909 }, { KEY_E, 14046 }, { KEY_E, 14182 }, { KEY_E, 14454 }, { KEY_E, 14591 }, { KEY_E, 14727 }, { KEY_E, 15000 }, { KEY_E, 15136 }, { KEY_E, 15272 }, { KEY_E, 15545 }, { KEY_E, 15682 }, { KEY_E, 15818 }, { KEY_E, 16091 }, { KEY_E, 16227 }, { KEY_E, 16363 }, { KEY_E, 16637 }, { KEY_E, 16773 }, { KEY_E, 16909 }, { KEY_Q, 17182 }, { KEY_Q, 17318 }, { KEY_Q, 17455 }, { KEY_W, 17727 }, { KEY_W, 17864 }, { KEY_W, 18000 }, { KEY_E, 18273 }, { KEY_E, 18409 }, { KEY_E, 18545 }, { KEY_E, 18818 }, { KEY_E, 18955 }, { KEY_E, 19091 }, { KEY_E, 19363 }, { KEY_E, 19500 }, { KEY_E, 19636 }, { KEY_E, 19908 }, { KEY_E, 20044 }, { KEY_E, 20181 }, { KEY_E, 20454 }, { KEY_E, 20591 }, { KEY_E, 20727 }, { KEY_E, 20999 }, { KEY_E, 21272 }, { KEY_E, 21545 }
};

inline Pick* track;
inline size_t trackSize;
inline int trackIndex;

// UI
inline constexpr float SCREEN_SCALE_DIVISOR = 700.0f;
inline float unscaledKeySize = 80.0f;
inline float bridgeOffset = 0.9f;
inline float stringWidth = 3.0f;
inline float barsDistance = 517.0f / 2.0f; // ms
inline float barsWidth = 2.0f;

inline Vector2 screenSize;
inline float screenScale;
inline float keySize;

// Text
inline Font defaultFont;

struct Text {
    std::string str;
    Color color = WHITE;

    Font* font = &defaultFont;
    float size = 32.0f;
    float spacing = 2.0f;

    Vector2 position = { 0.5f, 0.5f };
};

Text menuText = {
    "Press Enter to Start",
    BLACK,
    &defaultFont,
    20.0f,
    4.0f,
    { 0.5f, 0.93f }
};

Text endSubtitle = {
    "Press Enter to Restart",
    WHITE,
    &defaultFont,
    40.0f,
    4.0f,
    { 0.5f, 0.85f }
};

// Textures
inline Texture2D key1Texture, key2Texture, key3Texture, key4Texture;
inline Texture2D logotypeTexture;

// Sounds
inline Sound key1Sound, key2Sound, key3Sound, key4Sound, keyMissSound;

// Program State
enum ProgramState {
    menuState,
    choosingState,
    playingState,
    endState
};

ProgramState programState = menuState;

// track.h
inline void loadTrack();
inline void unloadTrack();
inline bool isValidStroke(KeyboardKey key, long long ms);
inline void registerKeyPress(unsigned int key);
inline void checkForLateKeys();

// graphics.h
inline void drawText(const Text& text);
inline void InitGraphics();
inline void drawMenu();
inline void drawScore();
inline void drawFretboard();
inline void drawKeys();
inline void drawEndScreen();

// assets.h
void loadImages();
void unloadImages();
void drawTexture(const Texture2D& texture, Vector2 pos, float size);
void drawTexture(const Texture2D& texture, Vector2 pos, Vector2 size);
void loadSounds();
void unloadSounds();
void play(const Sound& sound);
void stop(const Sound& sound);
void loadFonts();
void unloadFonts();

// Utility
inline long long dtmsSince(const std::chrono::time_point<std::chrono::steady_clock> t)
{
    return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - t).count();
}

#endif // GLOBALS_H

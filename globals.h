#ifndef GLOBALS_H
#define GLOBALS_H

#include <chrono>
#include <string>
#include <vector>

#include "raylib.h"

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

enum CircleTextureType{
    none,
    tomato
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
    CircleTextureType circleTextureType;

    int r = 50;
    Color color = RED;
    bool intersectedWithMainCircle = false;

    int step = 1;
    void Draw()
    {
        if(circleTextureType == tomato){
            //draw tomato
        }
        else{
            DrawCircle(x, y, r, color);
        }
        
        // DrawText(TextFormat("%c", symbol), x, y, 50, WHITE);
        DrawText(TextFormat("%c", symbol), x - 15, y - 50, 50, WHITE);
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
        int x0;
        if (circleType == parabolicalRight){
            x0 = screenSize.x - 100;
        }
        else {
            x0 = 100;
        } 
        int x1 = screenSize.x / 2;
        int yMax = -screenSize.y / 2;
        double left = std::min(x0, x1);
        double right = std::max(x0, x1);
        double span = right - left;
        if (span == 0.0) return 0.0;

        double a = (-4.0 * yMax) / (span * span);
        return a * (x - x0) * (x - x1) + screenSize.y - 200;
    }
};

inline std::vector<Circle> circles;

struct MainCircle {
    int x = 500;
    int y = 800;
    int r = 50;
    void Draw(CircleTextureType circleTextureType)
    {
        // todo fix with switch
        if(circleTextureType == tomato){
            //draw tomato
        }
        else{
            DrawCircleLines(x, y, r, GREEN);
        }

        
    }

    bool Intersect(Circle circle){
        return circle.x - circle.r >= x - r && circle.x + circle.r <= x + r && circle.y - circle.r >= y - r && circle.y + circle.r <= y + r;
    }
};

inline MainCircle mainCircle = {};

inline const size_t track1Size = 127;
inline Pick track1[track1Size] = {
    {KEY_Q,630}, {KEY_W,1100}, {KEY_Q,1542}, {KEY_E,2012}, {KEY_Q,2451}, {KEY_W,2917}, {KEY_Q,3358}, {KEY_E,3801}, {KEY_Q,4242}, {KEY_W,4676}, {KEY_Q,5126}, {KEY_E,5584}, {KEY_Q,6050}, {KEY_W,6515}, {KEY_Q,6935}, {KEY_E,7409}, {KEY_Q,7883}, {KEY_W,8350}, {KEY_Q,8760}, {KEY_E,9211}, {KEY_Q,9653}, {KEY_W,10093}, {KEY_Q,10562}, {KEY_E,10974}, {KEY_Q,11470}, {KEY_W,11890}, {KEY_Q,12308}, {KEY_E,12789}, {KEY_Q,13251}, {KEY_W,13663}, {KEY_Q,14104}, {KEY_E,14568}, {KEY_Q,15056}, {KEY_W,15513}, {KEY_Q,15954}, {KEY_E,16377}, {KEY_Q,16789}, {KEY_W,17221}, {KEY_Q,17677}, {KEY_E,18100}, {KEY_Q,18556}, {KEY_W,19008}, {KEY_Q,19459}, {KEY_E,19901}, {KEY_Q,20376}, {KEY_W,20833}, {KEY_Q,21243}, {KEY_E,21704}, {KEY_Q,22180}, {KEY_W,22641}, {KEY_Q,23084}, {KEY_E,23508}, {KEY_Q,23958}, {KEY_W,24399}, {KEY_Q,24845}, {KEY_E,25287}, {KEY_Q,25756}, {KEY_W,26191}, {KEY_Q,26627}, {KEY_E,27074}, {KEY_Q,27536}, {KEY_W,27913}, {KEY_Q,28390}, {KEY_E,28857}, {KEY_Q,29330}, {KEY_W,29779}, {KEY_Q,30230}, {KEY_E,30691}, {KEY_Q,31133}, {KEY_W,31590}, {KEY_Q,32018}, {KEY_E,32489}, {KEY_Q,32956}, {KEY_W,33398}, {KEY_Q,33834}, {KEY_E,34304}, {KEY_Q,34729}, {KEY_W,35151}, {KEY_Q,35576}, {KEY_E,36022}, {KEY_Q,36473}, {KEY_W,36920}, {KEY_Q,37387}, {KEY_E,37851}, {KEY_Q,38296}, {KEY_W,38771}, {KEY_Q,39207}, {KEY_E,39664}, {KEY_Q,40180}, {KEY_W,40621}, {KEY_Q,41062}, {KEY_E,41515}, {KEY_Q,41984}, {KEY_W,42431}, {KEY_Q,42871}, {KEY_E,43350}, {KEY_Q,43813}, {KEY_W,44254}, {KEY_Q,44711}, {KEY_E,45181}, {KEY_Q,45602}, {KEY_W,46038}, {KEY_Q,46473}, {KEY_E,46926}, {KEY_Q,47348}, {KEY_W,47812}, {KEY_Q,48254}, {KEY_E,48719}, {KEY_Q,49195}, {KEY_W,49666}, {KEY_Q,50057}, {KEY_E,50514}, {KEY_Q,50970}, {KEY_W,51434}, {KEY_Q,51854}, {KEY_E,52321}, {KEY_Q,52742}, {KEY_W,53186}, {KEY_Q,53617}, {KEY_E,54068}, {KEY_Q,54529}, {KEY_W,55006}, {KEY_Q,55421}, {KEY_E,55862}, {KEY_Q,56323}, {KEY_W,56760}, {KEY_Q,57159}
};

inline Pick* track;
inline size_t trackSize;
inline int trackIndex;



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
inline Music level1Music;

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

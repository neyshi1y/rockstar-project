#ifndef ASSETS_H
#define ASSETS_H

#include "globals.h"

inline void loadFonts()
{
    defaultFont = LoadFontEx("data/fonts/ARCADE_N.TTF", 256, nullptr, 0);
}

inline void unloadFonts()
{
    UnloadFont(defaultFont);
}

inline void loadImages()
{
    key1Texture = LoadTexture("data/textures/key1.png");
    key2Texture = LoadTexture("data/textures/key2.png");
    key3Texture = LoadTexture("data/textures/key3.png");
    key4Texture = LoadTexture("data/textures/key4.png");
    logotypeTexture = LoadTexture("data/textures/kitchenRockstarMain.png");
}

inline void unloadImages()
{
    UnloadTexture(key1Texture);
    UnloadTexture(key2Texture);
    UnloadTexture(key3Texture);
    UnloadTexture(key4Texture);
    UnloadTexture(logotypeTexture);
}

inline void drawTexture(const Texture2D& texture, const Vector2 pos, const float size)
{
    drawTexture(texture, pos, { size, size });
}

inline void drawTexture(const Texture2D& texture, const Vector2 pos, const Vector2 size)
{
    const Rectangle source = { 0.0f, 0.0f, static_cast<float>(texture.width), static_cast<float>(texture.height) };
    const Rectangle destination = { pos.x, pos.y, size.x, size.y };
    DrawTexturePro(texture, source, destination, { 0.0f, 0.0f }, 0.0f, WHITE);
}

inline void loadSounds()
{
    key1Sound = LoadSound("data/sounds/1.ogg");
    key2Sound = LoadSound("data/sounds/2.ogg");
    key3Sound = LoadSound("data/sounds/3.ogg");
    key4Sound = LoadSound("data/sounds/4.ogg");
    keyMissSound = LoadSound("data/sounds/miss.ogg");
    level1Music = LoadMusicStream("data/sounds/level1Music.wav");
}

inline void unloadSounds()
{
    UnloadSound(key1Sound);
    UnloadSound(key2Sound);
    UnloadSound(key3Sound);
    UnloadSound(key4Sound);
    UnloadSound(keyMissSound);
    UnloadMusicStream(level1Music);
}

inline void play(const Sound& sound)
{
    PlaySound(sound);
}

inline void stop(const Sound& sound)
{
    StopSound(sound);
}

#endif // ASSETS_H

#pragma once

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <string>

class Sprite {

private:
    std::string pngPath;    /* String of path to sprite sheet for animation */
    int frameCount = 0;     /*  Number of frames in the spritesheet */
    int frameWidth = 0;   /*  Width of the frame in the spritesheet */
    int frameHeight = 0;  /*  Height of the frame in the spritesheet */
    int animationDelay = 0; /* Number of iterations between the animation frames (determines delay) */
    SDL_Texture* texture = nullptr;

    int animTimer = 0;      /* Counter tracking time between frame changes */
    int currentFrame = 0; /* Tracker for animations current frame */
    Uint32 lastFrameTime = 0;

public:
    Sprite(SDL_Renderer* renderer, const std::string& path, int width, int height, int count, int delay);
    ~Sprite();
    void drawSprite(SDL_Renderer* renderer, float x, float y);
};
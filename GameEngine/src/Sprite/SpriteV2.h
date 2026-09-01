#pragma once
#include <SDL3/SDL.h>

typedef struct {
    const char* pngPath;    /* String of path to sprite sheet for animation */
    int frameCount;     /*  Number of frames in the spritesheet */
    int frameWidth;   /*  Width of the frame in the spritesheet */
    int frameHeight;  /*  Height of the frame in the spritesheet */
    int animationDelay; /* Number of iterations between the animation frames (determines delay) */
    SDL_Texture* texture; /* Texture for png to load as */
    int animTimer;      /* Counter tracking time between frame changes */
    int currentFrame ; /* Tracker for animations current frame */
    Uint32 lastFrameTime;
} Sprite;


Sprite* createSprite(const char* pngPath, int frameCount, int frameWidth, int frameHeight, int animationDelay, SDL_Renderer* renderer);
void destroySprite(Sprite* sprite);
void drawSprite(SDL_Renderer* renderer, float x, float y, Sprite* sprite);

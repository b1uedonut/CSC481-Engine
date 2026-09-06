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

/*
* Constructor for Sprite object that takes the png path of the sprite, its dimensions, frame count and animation
* delay, along with the renderer for it
* @param pngPath path to png for sprite
* @param frameCount of sprite's animation
* @param frameWidth of sprite
* @param frameHeight of sprite
* @param animationDelay for sprite's given animation
* @param rendrer SDL renderer for given sprite
*/
Sprite* createSprite(const char* pngPath, int frameCount, int frameWidth, int frameHeight, int animationDelay, SDL_Renderer* renderer);

/*
* Will destroy given sprite object
* @param sprite object to be destroyed
*/
void destroySprite(Sprite* sprite);

/*
* Draws a given sprite using the passed in sprite object, intended positions of x and y for the sprite,
* and teh renderer beign used to draw it
* @param renderer to be used to draw sprite
* @param x value for position of sprite to be drawn at
* @param y value for position of sprite to be drawn at
* @param sprite to be drawn onto screen
*/
void drawSprite(SDL_Renderer* renderer, float x, float y, Sprite* sprite);

//#include <SDL3/SDL.h>
//#include <SDL3_image/SDL_image.h>
//#include <SDL3/SDL_main.h>
#include "SpriteV2.h"
#include <string>
#include <stdexcept>

//*************Uses Code from the Feeling Loopy Activity

Sprite* createSprite(const char* pngPath, int frameCount, int frameWidth, int frameHeight, int animationDelay, SDL_Renderer* renderer) {
	// Malloc space for sprite object
    Sprite* newSprite = (Sprite*)malloc(sizeof(Sprite));
    // If fails, return NULL
    if (!newSprite) {
        return nullptr;
    }
    // Set sprite values to given constructor params
	newSprite->pngPath = pngPath;
	newSprite->frameCount = frameCount;
	newSprite->frameWidth = frameWidth;
	newSprite->frameHeight = frameHeight;
	newSprite->animationDelay = animationDelay;
    // Initialize texture and animation/frame timers
    SDL_Texture* texture = nullptr;
    newSprite->animTimer = 0;
    newSprite->currentFrame = 0;
    newSprite->lastFrameTime = 0;

    // Check that we can make a texture
    SDL_Surface* surface = SDL_LoadPNG(pngPath);
    if (!surface) {
        SDL_Log("Failed to load surface: %s", SDL_GetError());
        free(newSprite);
        return nullptr;
    }

    // Create sprite as texture from given surface
    newSprite->texture = SDL_CreateTextureFromSurface(renderer, surface);

    // Destroy now uneeded surface
    SDL_DestroySurface(surface);

    // Test to ensure texture was loaded
    if (!newSprite->texture) {
        SDL_Log("Couldn't create texture: %s", SDL_GetError());
        free(newSprite);
        return nullptr;
    }

    // Set frame times to starting values
    newSprite->lastFrameTime = 1;
    newSprite->currentFrame = 0;

	return newSprite;
}

void destroySprite(Sprite* sprite) {
    if (sprite != nullptr) {
        if (sprite->texture) {
            SDL_DestroyTexture(sprite->texture);
            sprite->texture = nullptr;
            //free(sprite);
        }
    }
}

void drawSprite(SDL_Renderer* renderer, float x, float y, Sprite* sprite) {

    // Check that there is a texture
    if (!sprite->texture) return;

    // Increment frameTime variable before draw
    sprite->lastFrameTime += 1;

    // Change the frame if enough interations performed since the last
    if (sprite->lastFrameTime > sprite->animationDelay) {
        sprite->currentFrame++;
        sprite->lastFrameTime = 0;
    }
    if (sprite->currentFrame >= sprite->frameCount) {
        sprite->currentFrame = 0;
    }

    //Set Background to Blue
    SDL_SetRenderDrawColor(renderer, 112, 197, 206, 255);

    //Clear Screen
    
    // Source (src) Rectangle is capturing the image from the spritesheet
    SDL_FRect srcRect = { /* x(position), y(position), width, height */
        (float)(sprite->currentFrame * sprite->frameWidth),
        0.0f,
        (float)sprite->frameWidth,
        (float)sprite->frameHeight
    };

    // Destination (dst) Rectangle is drawing the image on the window
    SDL_FRect dstRect = { /* x(position), y(position), width, height */
        x,
        y,
        (float)sprite->frameWidth,
        (float)sprite->frameHeight
    };

    // Render sprite texture using given renderer, sprite texture, and src and dest rectangles
    SDL_RenderTexture(renderer, sprite->texture, &srcRect, &dstRect);

}

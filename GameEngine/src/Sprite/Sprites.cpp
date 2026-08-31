#include "Sprites.h"

Sprite::Sprite(SDL_Renderer* renderer, const std::string& path, int width, int height, int count, int delay)
    : pngPath(path),
    frameWidth(width),
    frameHeight(height),
    frameCount(count),
    animationDelay(delay),
    texture(nullptr)
{
    SDL_Surface* surface = SDL_LoadPNG(pngPath.c_str());
    if (!surface) {
        SDL_Log("Failed to load surface: %s", SDL_GetError());
        return;
    }

    texture = SDL_CreateTextureFromSurface(renderer, surface);

    SDL_DestroySurface(surface);

    // Test to ensure texture was loaded
    if (!texture) {
        SDL_Log("Couldn't create texture: %s", SDL_GetError());
        return;
    }

    lastFrameTime = 1;
    currentFrame = 0;

}

// Destruction of sprite frees GPU VRAM
Sprite::~Sprite() {
    if (texture) {
        SDL_DestroyTexture(texture);
        texture = nullptr;
    }
}

void Sprite::drawSprite(SDL_Renderer* renderer, float x, float y) {

    // Check that there is a texture
    if (!texture) return;

    lastFrameTime += 1;

    // Change the frame if enough interations performed since the last
    if (lastFrameTime > animationDelay) {
        currentFrame++;
        lastFrameTime = 0;
    }
    if (currentFrame >= frameCount) {
        currentFrame = 0;
    }

    // Source (src) Rectangle is capturing the image from the spritesheet
    SDL_FRect srcRect = { /* x(position), y(position), width, height */
        (float)(currentFrame * frameWidth),
        0.0f,
        (float)frameWidth,
        (float)frameHeight
    };

    // Destination (dst) Rectangle is drawing the image on the window
    SDL_FRect dstRect = { /* x(position), y(position), width, height */
        x,
        y,
        frameWidth,
        frameHeight
    };

    SDL_RenderTexture(renderer, texture, &srcRect, &dstRect);

}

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
    Sprite(SDL_Renderer* renderer, const std::string& path, int width, int height, int count, int delay)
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
    ~Sprite() {
        if (texture) {
            SDL_DestroyTexture(texture);
            texture = nullptr;
        }
    }

    void drawSprite(SDL_Renderer* renderer, float x, float y) {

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
};

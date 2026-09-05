#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include "Object/Object.h"
#include "Object/ObjectHandler.h"
#include "Sprite/SpriteV2.h"
#include "IO/IO.h"
#include "Physics/Physics.h"
#include <chrono>

const int WINDOW_WIDTH = 512;  /*  Width of the game window to be created*/
const int WINDOW_HEIGHT = 512; /*  Height of the game window to be created*/
const int FRAME_COUNT = 4;     /*  Number of frames in the spritesheet */
const int FRAME_WIDTH = 64;   /*  Width of the frame in the spritesheet */
const int FRAME_HEIGHT = 64;  /*  Height of the frame in the spritesheet */
const int ANIMATION_DELAY = 100;/* Number of iterations between the animation frames (determines delay) */

int main(int argc, char *argv[])
{
    // Initialize the SDL library
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
        return 1;
    }

    // Create window and renderer
    SDL_Window *window = nullptr;
    SDL_Renderer *renderer = nullptr;
    
    // Initialize the window and renderer using SDL method
    if (!SDL_CreateWindowAndRenderer("Feeling Loopy", WINDOW_WIDTH, WINDOW_HEIGHT, 0, &window, &renderer)) {
        SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    char* png_path = nullptr;
    SDL_asprintf(&png_path, "%s../../Assets/darkworld_character_cainhurst_right.png", SDL_GetBasePath());

    Sprite* characterSprite = createSprite(png_path, FRAME_COUNT, FRAME_WIDTH, FRAME_HEIGHT, ANIMATION_DELAY, renderer);

    Object* newObject = createObjects("sprite", FRAME_WIDTH, FRAME_HEIGHT, 0, 0, 60, 9.81, characterSprite, true);
    Object* newObject = createObjects("sprite", FRAME_WIDTH, FRAME_HEIGHT, 0, 0, characterSprite, 9.6, true);


    char* png_path_Mossy = nullptr;
    SDL_asprintf(&png_path_Mossy, "%s../../Assets/darkworld_platform_mossystones_idle.png", SDL_GetBasePath());

    Sprite* mossSprite = createSprite(png_path_Mossy, 0, 128, 64, 0, renderer);

    Object* mossObj = createObjects("moss", FRAME_WIDTH, FRAME_HEIGHT, 100, 200, 0, 0, mossSprite, false);
    Object* mossObj = createObjects("moss", FRAME_WIDTH * 2, FRAME_HEIGHT, 100, 200, mossSprite, 9.6, false);

    // Main game loop condition variable
    bool running = true;

    // SDL_Event to capture event of window being closed
    SDL_Event event;

    auto timeSinceLastFrame = std::chrono::steady_clock::now();
    auto currentTime = std::chrono::steady_clock::now();
    float deltaTime = 0;

    // The main game loop
    while (running) {

        // Handle event of window close i.e. quit
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }
            if (event.type == SDL_EVENT_KEY_DOWN) {
                if (isKeyPressed(SDL_SCANCODE_D)) {
                    applyPhysics(newObject, 1, 0, 10);
                }
                if (isKeyPressed(SDL_SCANCODE_A)) {
                    applyPhysics(newObject, -1, 0, 10);
                }
                if (isKeyPressed(SDL_SCANCODE_W)) {
                    applyPhysics(newObject, 0, -1, 10);
                }
                if (isKeyPressed(SDL_SCANCODE_S)) {
                    applyPhysics(newObject, 0, 1, 10);
                }
                moved.push_front(newObject);
                SDL_Log(moved.front()->name);
                if (SDL_HasRectIntersectionFloat(newObject->collisionBox, mossObj->collisionBox)) {
                    SDL_Log("Test");
                }
            }
        }

        currentTime = std::chrono::steady_clock::now();
        deltaTime = std::chrono::duration<float>(currentTime - timeSinceLastFrame).count();
        updateObject(newObject, deltaTime);
        timeSinceLastFrame = currentTime;

        //if (checkCollisions().size() > 0) {
        //    SDL_Log("Collision Detected!");
        //}

        SDL_RenderClear(renderer);
        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
        SDL_RenderRect(renderer, newObject->collisionBox);
        SDL_RenderRect(renderer, mossObj->collisionBox);
        
        drawSprite(renderer, newObject->posX, newObject->posY, newObject->sRend);
        drawSprite(renderer, mossObj->posX, mossObj->posY, mossObj->sRend);

        SDL_RenderPresent(renderer);

    }

    destroySprite(newObject->sRend);
    destroyObject(newObject);
    destroySprite(mossObj->sRend);
    destroyObject(mossObj);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}

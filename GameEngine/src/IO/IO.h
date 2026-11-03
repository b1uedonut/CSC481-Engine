#pragma once
#include <SDL3/SDL.h>
#include <cstdlib>
#include "../Event/EventManager.h"

void keyPressed();
bool isKeyPressed(SDL_Scancode scanCode); // Returns whether a keyboard button is pressed
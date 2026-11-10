#pragma once
#include <SDL3/SDL.h>
#include <cstdlib>
#include "../Event/EventManager.h"

void keyPressed(); //Checks if any key is pressed then creates an event and queues it
bool isKeyPressed(SDL_Scancode scanCode); // Returns whether a keyboard button is pressed
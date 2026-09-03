#pragma once
#include <SDL3/SDL.h>
#include <cstdlib>

/*// Enum of directions for clarity
enum Direction {
	UP = 0,
	RIGHT,
	DOWN,
	LEFT
};

extern const bool* keyStates; // Array of keyboard inputs
extern int directionForces[4]; // Array of directional forces
extern const bool* buttonPresses; // Array of button presses

void updateInput(); // Updates array with current keyboard state*/

bool isKeyPressed(SDL_Scancode scanCode);
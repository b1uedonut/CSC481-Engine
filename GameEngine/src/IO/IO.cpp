#include "IO.h"

/*int directionForces[4] = {0, 0, 0, 0}; // Int array to hold directional inputs, Up/Right/Down/Left directions
const bool* keyStates = SDL_GetKeyboardState(NULL);

void findDirection() {
	if (keyStates[SDL_SCANCODE_W]) {
		directionForces[UP] = 1;
	}

	if (keyStates[SDL_SCANCODE_D]) {
		directionForces[RIGHT] = 1;
	}

	if (keyStates[SDL_SCANCODE_S]) {
		directionForces[DOWN] = 1;
	}

	if (keyStates[SDL_SCANCODE_A]) {
		directionForces[LEFT] = 1;
	}
}

void updateInput() {
	directionForces[0] = 0;
	directionForces[1] = 0;
	directionForces[2] = 0;
	directionForces[3] = 0; // Zeroes out array
	findDirection();
}*/

const bool* keyStates = SDL_GetKeyboardState(NULL);

bool isKeyPressed(SDL_Scancode scanCode) {
	return keyStates[scanCode];
}
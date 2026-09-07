#include "IO.h"

const bool* keyStates = SDL_GetKeyboardState(NULL); // Manager for keyboard inputs

bool isKeyPressed(SDL_Scancode scanCode) {
	return keyStates[scanCode];
}
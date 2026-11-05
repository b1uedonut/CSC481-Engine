#include "IO.h"

const bool* keyStates = SDL_GetKeyboardState(NULL); // Manager for keyboard inputs

void keyPressed() {
	for (int i = 0; i < SDL_SCANCODE_COUNT; i++) {
		if (keyStates[i]) {
			Event* inputEvent = new Event("Input");
			setComponent(inputEvent, "KeyCode", (SDL_Scancode) i);
			event.queueEvent(inputEvent);
		}
	}
}

bool isKeyPressed(SDL_Scancode scanCode) {
	return keyStates[scanCode];
}
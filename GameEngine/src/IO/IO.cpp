#include "IO.h"

const bool* keyStates = SDL_GetKeyboardState(NULL); // Manager for keyboard inputs

void keyPressed() {
	for (int i = 0; i < SDL_SCANCODE_COUNT; i++) {
		if (keyStates[i]) { //If any button is pressed
			Event* inputEvent = new Event("Input"); //Create a new event
			setComponent(inputEvent, "KeyCode", (SDL_Scancode) i); //Set it's keyCode to the button
			event.queueEvent(inputEvent); //Queue the event
		}
	}
}

bool isKeyPressed(SDL_Scancode scanCode) {
	return keyStates[scanCode];
}
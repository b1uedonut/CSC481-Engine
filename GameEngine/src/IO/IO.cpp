#include "IO.h"

const bool* keyStates = SDL_GetKeyboardState(NULL); // Manager for keyboard inputs

void keyPressed() {
	Event* inputEvent = new Event("Input"); //Create a new event
	setComponent(inputEvent, "NumKeyCodes", 0);
	std::list<SDL_Scancode> keys = {};
	for (int i = 0; i < SDL_SCANCODE_COUNT; i++) {
		if (keyStates[i]) { //If any button is pressed
			keys.push_back((SDL_Scancode)i); // Put keycode in list
			setComponent(inputEvent, "NumKeyCodes", inputEvent->getComponent<int>("NumKeyCodes") + 1); // Increment 
		}
	}
	if (inputEvent->getComponent<int>("NumKeyCodes") > 0) {
		setComponent(inputEvent, "KeyCodes", keys);
		event.queueEvent(inputEvent); //Queue the event
	}
	else {
		delete inputEvent;
	}
}

bool isKeyPressed(SDL_Scancode scanCode) {
	return keyStates[scanCode];
}
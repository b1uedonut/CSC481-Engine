#include "EventManager.h"

std::list<Event*> events;

void onPlayerDeath(Event* event) {
	if (player != nullptr)
		killPlayer(player);
}

void subscribeDeathEvent() {
	Event* deathEvent = new Event("Death");
	events.push_back(deathEvent);
	event.subscribe("Death", [&](Event *) { onPlayerDeath(deathEvent); });
}

void onPlayerInput(Event* event) {
	if (hasComponent(event, "KeyCode")) {
		SDL_Keycode key = event->getComponent<SDL_Keycode>("KeyCode");
		if (key == SDL_SCANCODE_W) {
			//
		}
		else if (key == SDL_SCANCODE_A) {
			//
		}
		else if (key == SDL_SCANCODE_S) {
			//
		}
		else if (key == SDL_SCANCODE_D) {
			//
		}
	}
}

void subscribeInputEvent(SDL_Keycode key) {
	Event* inputEvent = new Event("Input");
	setComponent(inputEvent, "KeyCode", key);
	events.push_back(inputEvent);
	event.subscribe("Input", [&](Event *) { onPlayerDeath(inputEvent); });
}

void setComponent(Event* event, const std::string& key, eventComponent value) {
	//set the key of the component to the given value
	event->eventComponents[key] = value;
}

bool hasComponent(Event* event, const std::string& key) {
	// return whether the given key was found in the eventComponents map or not
	return event->eventComponents.find(key) != event->eventComponents.end();
}
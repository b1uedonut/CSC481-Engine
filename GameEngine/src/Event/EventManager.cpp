#include "EventManager.h"

std::list<Event*> events;
std::unordered_map<std::string, std::vector<std::function<void(Event*)>>> EventManager::listeners;
std::queue< Event* > EventManager::m_eventQueue;

void onPlayerDeath(Event* event) {
	SDL_Log("deathEvent");
	if (player != nullptr)
		killPlayer(player);
	delete event;
}

void subscribeDeathEvent() {
	event.subscribe("Death", onPlayerDeath);
}

void onPlayerInput(Event* event) {
	SDL_Log("onPlayerInput");
	if (hasComponent(event, "KeyCode")) {
		SDL_Scancode key = event->getComponent<SDL_Scancode>("KeyCode");
		if (key == SDL_SCANCODE_W) {
			SDL_Log("Up");
			//
		}
		else if (key == SDL_SCANCODE_A) {
			SDL_Log("Left");
			//
		}
		else if (key == SDL_SCANCODE_S) {
			SDL_Log("Down");
			//
		}
		else if (key == SDL_SCANCODE_D) {
			SDL_Log("Right");
			//
		}
	}

	delete event;
}

void onObjectCollision() {

}

void subscribeCollisionEvent() {
	event.subscribe("Collision", NULL);
}

void subscribeInputEvent() {
	event.subscribe("Input", onPlayerInput);
}

void setComponent(Event* event, const std::string& key, eventComponent value) {
	//set the key of the component to the given value
	event->eventComponents[key] = value;
}

bool hasComponent(Event* event, const std::string& key) {
	// return whether the given key was found in the eventComponents map or not
	return event->eventComponents.find(key) != event->eventComponents.end();
}
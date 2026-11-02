#include "EventManager.h"

std::list<Event*> events;

void onPlayerDeath() {

}

void subscribeDeathEvent() {
	Event* deathEvent = new Event("Death", [&]() { onPlayerDeath(); });
	events.push_back(deathEvent);
	event.subscribe(deathEvent);
}
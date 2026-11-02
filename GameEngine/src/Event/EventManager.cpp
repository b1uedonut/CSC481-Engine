#include "EventManager.h"

Event(const char* name, Handler handler) {
	this.name = name;
	this.handler = handler;
}

void onPlayerDeath() {

}

void subscribeDeathEvent() {
	Event* deathEvent = new Event("Death", onPlayerDeath());
	event.subscribe(deathEvent);
}
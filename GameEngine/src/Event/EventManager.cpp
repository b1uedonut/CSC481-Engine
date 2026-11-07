#include "EventManager.h"
#include "../Object/ObjectHandler.h"
#include "../IO/IO.h"
#include "../Client/Client.h"

std::list<Event*> events;
std::unordered_map<std::string, std::vector<std::function<void(Event*)>>> EventManager::listeners;
std::queue< Event* > EventManager::m_eventQueue;

//void onPlayerDeath(Event* event) {
//	SDL_Log("deathEvent");
//	if (player != nullptr)
//		killPlayer(player);
//	delete event;
//}

void subscribeDeathEvent() {
	event.subscribe("Death", onPlayerDeath);
}

//void onPlayerInput(Event* event) {
//	SDL_Log("onPlayerInput");
//	if (hasComponent(event, "KeyCode")) {
//        SDL_Scancode key = event->getComponent<SDL_Scancode>("KeyCode");
//        if (isKeyPressed(SDL_SCANCODE_W)) {
//            SDL_Log("Up");
//            //
//        }
//        else if (key == SDL_SCANCODE_A) {
//            SDL_Log("Left");
//            //
//        }
//        else if (key == SDL_SCANCODE_S) {
//            SDL_Log("Down");
//            //
//        }
//        else if (key == SDL_SCANCODE_D) {
//            SDL_Log("Right");
//            //
//        }
//	}
//
//	delete event;
//}

void subscribeInputEvent(std::function<void(Event *)> inputHandler) {
    event.subscribe("Input", inputHandler);
}

void onObjectCollision(Event* event) {
    std::list<std::list<Object*>> collides = checkCollisions();
    if (!collides.empty()) {
        for (auto o : collides) {
            Object* collider = o.front();
            Object* collidee = o.back();

            float left = (collider->posX + collider->width) - collidee->posX;
            float right = (collidee->posX + collidee->width) - collider->posX;
            float up = (collider->posY + collider->height) - collidee->posY;
            float down = (collidee->posY + collidee->height) - collider->posY;

            float minX = 0;
            float minY = 0;
            float min = 0;

            if (left < right) {
                minX = left;
            }
            else {
                minX = right;
            }

            if (up < down) {
                minY = up;
            }
            else {
                minY = down;
            }

            if (minX < minY) {
                min = minX;
            }
            else {
                min = minY;
            }

            if (min == up) {
                collider->posY = (collidee->posY - collider->height); // Up
                if (hasComponent(collider, "targetPosY")) {
                    setComponent(collider, "targetPosY", collidee->posY - collider->height);
                }
            }
            else if (min == left) {
                collider->posX = (collidee->posX - collider->width); // Left
            }
            else if (min == right) {
                collider->posX = (collidee->posX + collidee->width); // Right
            }
            else if (min == down) {
                collider->posY = (collidee->posY + collidee->height); // Down
            }
        }
    }
    delete event;
}

void subscribeCollisionEvent() {
	event.subscribe("Collision", onObjectCollision);
}

void onPlayerSpawn(Event* event) {
    delete event;
}

void subscribeSpawnEvent() {
    event.subscribe("Spawn", onPlayerSpawn);
}

void setComponent(Event* event, const std::string& key, eventComponent value) {
	//set the key of the component to the given value
	event->eventComponents[key] = value;
}

bool hasComponent(Event* event, const std::string& key) {
	// return whether the given key was found in the eventComponents map or not
	return event->eventComponents.find(key) != event->eventComponents.end();
}
#include "EventManager.h"
#include "../Object/ObjectHandler.h"
#include "../IO/IO.h"
#include "../Client/Client.h"

std::unordered_map<std::string, std::vector<std::function<void(Event*)>>> EventManager::listeners;
std::queue< Event* > EventManager::m_eventQueue;

void subscribeDeathEvent(std::function<void(Event*)> deathHandler) { //Subscribe a new death event
    if (deathHandler == NULL) { //If the function is NULL, subscribe the default
        event.subscribe("Death", onPlayerDeath);
    }
    else { //Else subscribe the custom function
        event.subscribe("Death", deathHandler);
    }
}

void subscribeInputEvent(std::function<void(Event *)> inputHandler) { //Subscribe a new input event, there is no default
    event.subscribe("Input", inputHandler);
}

void onObjectCollision(Event* event) {
    Object* collider = event->getComponent<Object*>("collider"); // Gets collider from event
    Object* collidee = event->getComponent<Object*>("collidee"); // Gets collidee from event

    // Check if object has collision
    if (hasComponent(collider, "noCol") || hasComponent(collidee, "noCol")) {
        return;
    }

    // Calculates object displacements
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
    
    // Sets object onBlock boolean flag
    if (min != up) {
        if (hasComponent(collider, "onBlock")) {
            setComponent(collider, "onBlock", false);
        }
    }

    // Updates object Y position if onBlock
    if (min == up) {
        collider->posY = (collidee->posY - collider->height); // Up
        if (hasComponent(collider, "targetPosY")) {
            setComponent(collider, "targetPosY", collidee->posY - collider->height);
        }
        if (hasComponent(collider, "onBlock")) {
            setComponent(collider, "onBlock", true);
        }
    }
    else if (min == left) {
        collider->posX = (collidee->posX - collider->width); // Left
        if (hasComponent(collider, "targetPosX")) {
            setComponent(collider, "targetPosX", collidee->posX - collider->width);
        }
    }
    else if (min == right) {
        collider->posX = (collidee->posX + collidee->width); // Right
        if (hasComponent(collider, "targetPosX")) {
            setComponent(collider, "targetPosX", collidee->posX + collidee->width);
        }
    }
    else if (min == down) {
        collider->posY = (collidee->posY + collidee->height); // Down
        if (hasComponent(collider, "targetPosY")) {
            setComponent(collider, "targetPosY", collidee->posY + collidee->height);
        }
    }
    delete event;
}

// Subscribe a new collision event, passing in default handler if no special case function given to collision
void subscribeCollisionEvent(std::function<void(Event*)> collisionHandler) {
    if (collisionHandler == NULL) {
        event.subscribe("Collision", onObjectCollision);
    }
    else {
        event.subscribe("Collision", collisionHandler);
    }
}

// Spawn player at its stored spawn point
void onPlayerSpawn(Event* event) {
    if (hasComponent(player, "spawnPointX") && hasComponent(player, "spawnPointY")) {
        player->posX = player->getComponent<float>("spawnPointX");
        player->posY = player->getComponent<float>("spawnPointY");

        if (hasComponent(player, "targetPosX") && hasComponent(player, "targetPosY")) {
            setComponent(player, "targetPosX", player->getComponent<float>("spawnPointX"));
            setComponent(player, "targetPosY", player->getComponent<float>("spawnPointY"));
        }

        if (hasComponent(player, "collisionBox")) {
            SDL_FRect* collisionBox = player->getComponent<SDL_FRect*>("collisionBox");
            collisionBox->x = player->posX;
            collisionBox->y = player->posY;
            setComponent(player, "collisionBox", collisionBox);
        }
    }
    delete event;
}

// Subscribe spawn event with player spawn as default
void subscribeSpawnEvent(std::function<void(Event*)> spawnHandler) {
    if (spawnHandler == NULL) {
        event.subscribe("Spawn", onPlayerSpawn);
    }
    else {
        event.subscribe("Spawn", spawnHandler);
    }
}

void setComponent(Event* event, const std::string& key, eventComponent value) {
	//set the key of the component to the given value
	event->eventComponents[key] = value;
}

bool hasComponent(Event* event, const std::string& key) {
	// return whether the given key was found in the eventComponents map or not
	return event->eventComponents.find(key) != event->eventComponents.end();
}
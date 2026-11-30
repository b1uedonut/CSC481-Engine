#include "ObjectHandler.h"
#include "../Client/Client.h"
#include "../Event/EventManager.h"

std::list<Object*> objects;
std::forward_list<Object*> moveable;
std::forward_list<Object*> statics;
std::forward_list<Object*> moved;

const char* playerName = nullptr;
int playerWidth = 0;
int playerHeight = 0;
float playerPosX = 0.0f;
float playerPosY = 0.0f;
float playerSpeed = 0.0f;
float playerJumpspeed = 0.0f;
float playerGravity = 0.0f;

Sprite* playerSprite = nullptr;
bool playerIsMovable = false;

int objectCount = 0;
Object* player = nullptr;
Object* platform = nullptr;
Sprite* platformSprite = nullptr;

 //float speed, float jumpSpeed, float gravity, Sprite* sRend removed params for obj restructure
Object* createObjects(const char* name, int width, int height, float posX, float posY, bool isMovable, bool dynamicPlatform) {
	//speed, jumpSpeed, gravity, sRend removed params
	Object* newObject = new Object(name, objectCount, width, height, posX, posY); //Create a new object
	if (!newObject) {
		return NULL;
	}
	if (isMovable && !dynamicPlatform) {
		moveable.push_front(newObject); //If the object is able to be moved, put it in the movable list (except dynamic platforms which are handled elsewhere)
	}
	if (isMovable) { //If anything is moveable, it needs a target position
		setComponent(newObject, "targetPosX", posX);
		setComponent(newObject, "targetPosY", posY);
	}
	else {
		statics.push_front(newObject); //If the object is not able to be moved, put it in the statics list
	}
	if (!dynamicPlatform) { //We give everything a collision box except dynamic platform which is handled elsewhere
		setComponent(newObject, "collisionBox", new SDL_FRect(posX, posY, width, height));
	}

	newObject->objectId = -1;

	if (dynamicPlatform) {
		setComponent(newObject, "isDynamic", true);
	}

	objects.push_front(newObject); //Put the object in the objects list
	objectCount++;
	return newObject;
}

std::list<std::list<Object*>> checkCollisions() {
	std::list<std::list<Object*>> collisions; //2D array of collisions
	int currentCollision = 0;
	for (auto* o : moveable) { //Check the objects that are moveable
		for (auto* p : objects) { //Against all the objects
			if (o == p) {
				continue; //If the objects are the same, continue
			}
			if (hasComponent(o, "collisionBox") && hasComponent(p, "collisionBox")) {

				if (SDL_HasRectIntersectionFloat(o->getComponent<SDL_FRect*>("collisionBox"), p->getComponent<SDL_FRect*>("collisionBox"))) { //If the collision boxes for the objects overlap
					Event* collision = new Event("Collision"); // Sets up event for the collision
					setComponent(collision, "collider", o); // Passes collider object to event
					setComponent(collision, "collidee", p); // Passes collidee object to event
					event.queueEvent(collision); // Queue collision event
				}
			}
		}
	}
	return collisions;
}

void updateObjects(float deltaTime) {
	for (Object* o : objects) {
		updateObject(o, deltaTime);
	}
}

void setSpawnPoint(Object* player, float posX, float posY) {
	setComponent(player, "spawnPointX", posX);
	setComponent(player, "spawnPointY", posY);
}

void teleportObjects(float offset) {
	for (Object* o : objects) { 
		o->posX += (offset);

		if (hasComponent(o, "collisionBox")) {
			SDL_FRect* collisionBox = o->getComponent<SDL_FRect*>("collisionBox");
			collisionBox->x += (offset);
			setComponent(o, "collisionBox", collisionBox);
		}
	}
}

void teleportObject(Object* obj, float offset) {
	obj->posX += (offset);

	if (hasComponent(obj, "collisionBox")) {
		SDL_FRect* collisionBox = obj->getComponent<SDL_FRect*>("collisionBox");
		collisionBox->x += (offset);
		setComponent(obj, "collisionBox", collisionBox);
	}
}

void teleportObjectY(Object* obj, float newPos) {
	obj->posY = (newPos);

	if (hasComponent(obj, "collisionBox")) {
		SDL_FRect* collisionBox = obj->getComponent<SDL_FRect*>("collisionBox");
		collisionBox->y = (newPos);
		setComponent(obj, "collisionBox", collisionBox);
	}
}

void killPlayer(Object* player) {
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
}

void moveObjects(float distanceMoved, float deltaTime) {
	for (Object* o : objects) {
		float offset = (distanceMoved * deltaTime);
		o->posX -= offset;
		
		if (hasComponent(o, "collisionBox")) {
			SDL_FRect* collisionBox = o->getComponent<SDL_FRect*>("collisionBox");
			collisionBox->x -= offset;
			setComponent(o, "collisionBox", collisionBox);
		}

		if (hasComponent(o, "targetPosX")) {
			setComponent(o, "targetPosX", o->getComponent<float>("targetPosX") - offset);
		}
	}
}

void destroyObjects() {
	for (Object* o : objects) {
		if (hasComponent(o, "sprite")) {
			destroySprite(o->getComponent<Sprite*>("sprite"));
			o->objComponents.erase("sprite");
			//destroySprite(o->sRend);
		}
		//destroyObject(o);
	}
	objects.clear();
	player = nullptr;
	platform = nullptr;
}

void drawSprites(SDL_Renderer* renderer) {
	for (Object* o : objects) {
		if (hasComponent(o, "sprite")) {
			drawSprite(renderer, o->posX, o->posY, o->getComponent<Sprite*>("sprite"));
			//drawSprite(renderer, o->posX, o->posY, o->sRend);
		}
	}
}

void setPlayer(Object* mainPlayer) {
	//set player variable to pointer to a player instance to be referenced for future client connections that need a player object 
	player = mainPlayer;
}

Object* getPlayer() {
	//retrieve player variable
	return player;
}

void setPlatform(Object* mainPlatform) {
	//set platform variable to pointer to a platform instance to be referenced for any dynamic platforms instances from the server that need a platform object 
	platform = mainPlatform;
}

Object* getPlatform() {
	//retrieve platform variable
	return platform;
}

void setPlatformSprite(Sprite* mainPlatform) {
	//set pointer to platform sprite to be used for platform creation in client (must be separate from setPlatform as server is initialized before renderer)
	platformSprite = mainPlatform;
}

Sprite* getPlatformSprite() {
	//return pointer to platform sprite
	return platformSprite;
}

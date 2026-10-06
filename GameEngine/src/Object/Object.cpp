#include "Object.h"
#include <cstdlib>


void destroyObject(Object* obj) {
	free(obj);
}


Object* createObject(const char* name, int objectID, int width, int height, float posX, float posY, float speed, float jumpSpeed, float gravity, Sprite* sRend) {
	Object* newObject = (Object*)malloc(sizeof(Object)); //Construct a new object
	if (newObject) {
		newObject->name = name;
		newObject->width = width;
		newObject->height = height;
		newObject->posX = posX;
		newObject->posY = posY;
		newObject->targetPosX = posX;
		newObject->targetPosY = posY;
		newObject->speed = speed;
		newObject->jumpSpeed = jumpSpeed;
		newObject->sRend = sRend;
		newObject->gravity = gravity;
		newObject->collisionBox = new SDL_FRect(posX, posY, width, height);
		newObject->objectId = objectID;
	}
	return newObject;
}


void changeTargetPosition(Object* obj, float newPosX, float newPosY) { //Change the target position of the object
	obj->targetPosX = newPosX;
	obj->targetPosY = newPosY;
}

void updateObject(Object* obj, float deltaTime) { //Move the object towards the target position
	float distLeftX = obj->targetPosX - obj->posX;
	float distLeftY = obj->targetPosY - obj->posY;

	if (abs(distLeftX) > 0.05) {
		obj->posX += (obj->speed * (distLeftX / abs(distLeftX)) * deltaTime); //Move the object in the X direction
		obj->collisionBox->x = obj->posX; //Update the collision box to the objects position
	}
	if (abs(distLeftY) > 0.05) {
		obj->posY += (obj->jumpSpeed * (distLeftY / abs(distLeftY)) * deltaTime); //Move the object in the Y direction
		obj->collisionBox->y = obj->posY; //Update collision box
	}
	if (obj->gravity != 0) { //If the object has gravity, apply gravity
		obj->posY += (obj->gravity * 10 * deltaTime);
		obj->targetPosY += (obj->gravity * 10 * deltaTime); //We update the target position to account for gravity
		obj->collisionBox->y = obj->posY;
	}
}

void setComponent(Object* obj, const char* name, Component value) {
	obj->objComponents[name] = value;
}
#include "Object.h"
#include <cstdlib>


void destroyObject(Object* obj) {
	free(obj);
}


Object* createObject(const char* name, int width, int height, float posX, float posY, float speed, Sprite* sRend, float gravity) {
	Object* newObject = (Object*)malloc(sizeof(Object));
	if (newObject) {
		newObject->name = name;
		newObject->width = width;
		newObject->height = height;
		newObject->posX = posX;
		newObject->posY = posY;
		newObject->targetPosX = posX;
		newObject->targetPosY = posY;
		newObject->speed = speed;
		newObject->sRend = sRend;
		newObject->gravity = gravity;
		newObject->collisionBox = new SDL_FRect(posX, posY, width, height);
	}
	return newObject;
}


void changeTargetPosition(Object* obj, float newPosX, float newPosY) {
	obj->targetPosX = newPosX;
	obj->targetPosY = newPosY;
}

void updateObject(Object* obj, float deltaTime) {
	float distLeftX = obj->targetPosX - obj->posX;
	float distLeftY = obj->targetPosY - obj->posY;

	if (abs(distLeftX) > 0.05) {
		obj->posX += (obj->speed * (distLeftX / abs(distLeftX)) * deltaTime);
		obj->collisionBox->x = obj->posX;
	}
	if (abs(distLeftY) > 0.05) {
		obj->posY += (obj->speed * (distLeftY / abs(distLeftY)) * deltaTime);
		obj->collisionBox->y = obj->posY;
	}
	if (obj->gravity != 0) {
		obj->posY += (obj->gravity * 10 * deltaTime);
		obj->targetPosY += (obj->gravity * 10 * deltaTime);
		obj->collisionBox->y = obj->posY;
	}
}
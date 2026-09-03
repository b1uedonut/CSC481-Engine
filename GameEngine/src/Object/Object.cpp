
#include "Object.h"
#include <cstdlib>


Object* createObject(const char* name, int width, int height, int posX, int posY) {
	Object* newObject = (Object *) malloc(sizeof(Object));
	if (newObject) {
		newObject->name = name;
		newObject->width = width;
		newObject->height = height;
		newObject->posX = posX;
		newObject->posY = posY;
	}
	return newObject;
}

void destroyObject(Object* obj) {
	free(obj);
}



Object* createObject(const char* name, int width, int height, int posX, int posY, Sprite* sRend) {
	Object* newObject = (Object*)malloc(sizeof(Object));
	if (newObject) {
		newObject->name = name;
		newObject->width = width;
		newObject->height = height;
		newObject->posX = posX;
		newObject->posY = posY;
		newObject->sRend = sRend;
		newObject->collisionBox = new SDL_Rect(posX, posY, width, height);
	}
	return newObject;
}
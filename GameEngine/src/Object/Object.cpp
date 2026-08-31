
#include "Object.h"
#include <cstdlib>


Object* createObject(const char* name, int width, int height) {
	Object* newObject = (Object *) malloc(sizeof(Object));
	newObject->name = name;
	newObject->width = width;
	newObject->height = height;
	return newObject;
}

void destroyObject(Object* obj) {
	free(obj);
}



//Object* createObject(char* name, int width, int height, Sprites* sRend) {
//	Object* newObject;
//	newObject->name = name;
//	newObject->width = width;
//	newObject->height = height;
//	newObject->sRend = sRend;
//}
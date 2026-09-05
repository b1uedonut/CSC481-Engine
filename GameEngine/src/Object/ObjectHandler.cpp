
#include <forward_list>
#include "Object.h"
#include "ObjectHandler.h"

static std::forward_list<Object*> moveable;
static std::forward_list<Object*> objects;

Object* createObjects(const char* name, int width, int height, float posX, float posY, float speed, float gravity, Sprite* sRend, bool isMovable) {
	Object* newObject = createObject(name, width, height, posX, posY, speed, sRend, gravity);
	if (!newObject) {
		return NULL;
	}
	if (isMovable) {
		moveable.push_front(newObject);
	}
	objects.push_front(newObject);
	return newObject;
}


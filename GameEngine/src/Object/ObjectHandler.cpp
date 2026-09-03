
#include <forward_list>
#include "Object.h"

static std::forward_list<Object*> moveable;
static std::forward_list<Object*> objects;

Object* createObjects(const char* name, int width, int height, int posX, int posY, Sprite* sRend, bool isMovable) {
	Object* newObject = createObject(name, width, height, posX, posY, sRend);
	if (!newObject) {
		return NULL;
	}
	if (isMovable) {
		moveable.push_front(newObject);
	}
	objects.push_front(newObject);
}


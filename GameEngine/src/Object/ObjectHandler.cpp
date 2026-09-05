#include "ObjectHandler.h"

std::forward_list<Object*> objects;
std::forward_list<Object*> moveable;
std::forward_list<Object*> statics;
std::forward_list<Object*> moved;

Object* createObjects(const char* name, int width, int height, float posX, float posY, float speed, float gravity, Sprite* sRend, bool isMovable) {
	Object* newObject = createObject(name, width, height, posX, posY, speed, gravity, sRend);
	if (!newObject) {
		return NULL;
	}
	if (isMovable) {
		moveable.push_front(newObject);
	}
	else {
		statics.push_front(newObject);
	}

	objects.push_front(newObject);
	return newObject;
}

std::vector<std::array<Object*, 2>> checkCollisions() {
	std::vector<std::array<Object*, 2>> collisions;
	int currentCollision = 0;
	for (auto* o : moved) {
		for (auto* p : objects) {
			if (o == p) {
				continue;
			}
			if (SDL_HasRectIntersectionFloat(o->collisionBox, p->collisionBox)) {
				collisions.push_back({ o, p });
				SDL_Log("Collision Detected Here!");
			}
		}
	}
	moved.clear();
	return collisions;
}
#include "ObjectHandler.h"

//static std::forward_list<Object*> moveable;
//static std::forward_list<Object*> objects;

Object* createObjects(const char* name, int width, int height, int posX, int posY, float speed, float gravity, Sprite* sRend, bool isMovable) {
	Object* newObject = createObject(name, width, height, posX, posY, speed, sRend, gravity);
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
	SDL_Log("Pushed to objects");
	SDL_Log(objects.front()->name);
	return newObject;
}

std::vector<std::array<Object*, 2>> checkCollisions() {
	std::vector<std::array<Object*, 2>> collisions;
	int currentCollision = 0;
	for (auto* o : moved) {
		SDL_Log(o->name);
		for (Object* p : objects) {
			SDL_Log(p->name);
			if (SDL_HasRectIntersectionFloat(o->collisionBox, p->collisionBox)) {
				collisions.push_back({ o, p });
				SDL_Log("Collision Detected Here!");
			}
		}
		moved.remove(o);
	}
	return collisions;
}
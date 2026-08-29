#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

struct Object {
	char* name = nullptr;
	int width = 0;
	int height = 0;
	//SpriteRenderer* sRend = nullptr;
	// _Bool hasGravity = false;
	//Physics
};

public Object* createObject(char* name, int width, int height) {
	Object* newObject;
	newObject->name = name;
	newObject->width = width;
	newObject->height = height;
}

//public Object* createObject(char* name, int width, int height, SpriteRenderer* sRend) {
//	Object* newObject;
//	newObject->name = name;
//	newObject->width = width;
//	newObject->height = height;
//	newObject->sRend = sRend;
//}
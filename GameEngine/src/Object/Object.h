#pragma once
#include "../Sprite/SpriteV2.h"

typedef struct{
	const char* name;
	int width;
	int height;
	int posX;
	int posY;
	Sprite* sRend;
	SDL_FRect* collisionBox;
	float gravity;
	// bool hasGravity = false;
	//Physics
} Object;


void destroyObject(Object* obj);

Object* createObject(const char* name, int width, int height, int posX, int posY, Sprite* sRend, float gravity);
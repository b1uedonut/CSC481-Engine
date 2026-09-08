#pragma once
#include "../Sprite/SpriteV2.h"
#include <math.h>

typedef struct{
	const char* name;
	int width;
	int height;
	float posX;
	float posY;
	float targetPosX;
	float targetPosY;
	float speed;
	float jumpSpeed;
	Sprite* sRend;
	SDL_FRect* collisionBox;
	float gravity;
	// bool hasGravity = false;
	//Physics
} Object;


void destroyObject(Object* obj);

Object* createObject(const char* name, int width, int height, float posX, float posY, float speed, float jumpSpeed, float gravity, Sprite* sRend);

void changeTargetPosition(Object* obj, float newPosX, float newPosY);

void updateObject(Object* obj, float deltaTime);
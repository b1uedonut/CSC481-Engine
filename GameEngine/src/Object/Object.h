#pragma once
#include "../Sprite/SpriteV2.h"
#include <math.h>
#include <map>
#include <variant>

//this class is to be purely virtual, as stated in slides

using Component = std::variant<int, float, Sprite*, SDL_FRect*>;

typedef struct {
	const char* name;
	int objectId;
	int width;
	int height;
	float posX;
	float posY;
	std::map<const char*, Component> objComponents;
	//float targetPosX;
	//float targetPosY;
	//float speed;
	//float jumpSpeed;
	//Sprite* sRend;
	//SDL_FRect* collisionBox;
	//float gravity;
} Object;


void destroyObject(Object* obj);

Object* createObject(const char* name, int objectId, int width, int height, float posX, float posY);
	//float speed, float jumpSpeed, float gravity, Sprite* sRend

void changeTargetPosition(Object* obj, float newPosX, float newPosY);

void updateObject(Object* obj, float deltaTime);

void setComponent(Object* obj, const char* name, Component value);

bool hasComponent(Object* obj, const char* name);

//boiler plate code for getComponent, need to be in header because it is a template
template <typename T>
T getComponent(Object* obj, const char* name) {
	return std::get<T>(obj->objComponents.at(name));
}

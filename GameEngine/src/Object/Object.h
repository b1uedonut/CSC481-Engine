#pragma once
#include "../Sprite/SpriteV2.h"
#include <math.h>
#include <map>
#include <variant>
#include <string>

//this class is to be purely virtual, as stated in slides

using Component = std::variant<int, float, bool, Sprite*, SDL_FRect*, SDL_Color>;


class Object {
public:

	const char* name;
	int objectId;
	int width;
	int height;
	float posX;
	float posY;
	std::map<std::string, Component> objComponents;

	Object(const char* name, int objectID, int width, int height, float posX, float posY);

	//boiler plate code for getComponent, need to be in header because it is a template
	template <typename T>
	T getComponent(const std::string& key) {
		return std::get<T>(objComponents.at(key));
	}
	//void destroyObject();
};

//
//typedef struct {
//	const char* name;
//	int objectId;
//	int width;
//	int height;
//	float posX;
//	float posY;
//	std::map<std::string, Component> objComponents;
//	//float targetPosX;
//	//float targetPosY;
//	//float speed;
//	//float jumpSpeed;
//	//Sprite* sRend;
//	//SDL_FRect* collisionBox;
//	//float gravity;
//} Object;


void destroyObject(Object* obj);

Object* createObject(const char* name, int objectId, int width, int height, float posX, float posY);
	//float speed, float jumpSpeed, float gravity, Sprite* sRend

void changeTargetPosition(Object* obj, float newPosX, float newPosY);

void updateObject(Object* obj, float deltaTime);

void updateServerObject(Object* obj);

void setComponent(Object* obj, const std::string& key, Component value);

bool hasComponent(Object* obj, const std::string& key);



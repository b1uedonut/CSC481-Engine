#pragma once
#include "../Sprite/SpriteV2.h"
#include <math.h>
#include <map>
#include <variant>
#include <string>

//this class is to be purely virtual, as stated in slides

//component for objComponents map
using Component = std::variant<int, float, bool, Sprite*, SDL_FRect*, SDL_Color>;


class Object {
public:

	const char* name;
	int objectId;
	int width;
	int height;
	float posX;
	float posY;
	//map of arbitrary components of object
	std::map<std::string, Component> objComponents;

	Object(const char* name, int objectID, int width, int height, float posX, float posY);

	//boiler plate code for getComponent, need to be in header because it is a template
	template <typename T>
	T getComponent(const std::string& key) {
		return std::get<T>(objComponents.at(key));
	}
	//void destroyObject();
};

void destroyObject(Object* obj); //destroy given object and free any values needed to be freed

Object* createObject(const char* name, int objectId, int width, int height, float posX, float posY); //create pointer to object given params

void changeTargetPosition(Object* obj, float newPosX, float newPosY); //change target position for object, used for physics

void updateObject(Object* obj, float deltaTime); //update given object with given delta time

void updateServerObject(Object* obj); //update server object, using no delta time or target positions

void setComponent(Object* obj, const std::string& key, Component value); //set given component for object

bool hasComponent(Object* obj, const std::string& key); //return bool on whether given component key is stored for the object



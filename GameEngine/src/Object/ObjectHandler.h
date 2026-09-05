#pragma once
#include <forward_list>
#include <vector>
#include <array>
#include "Object.h"

extern std::forward_list<Object*> objects;
extern std::forward_list<Object*> moveable;
extern std::forward_list<Object*> statics;
extern std::forward_list<Object*> moved;

Object* createObjects(const char* name, int width, int height, float posX, float posY, float speed, float gravity, Sprite* sRend, bool isMovable);
std::vector<std::array<Object*, 2>> checkCollisions();
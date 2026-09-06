#pragma once
#include <forward_list>
#include <vector>
#include <array>
#include "Object.h"

static std::forward_list<Object*> objects;
static std::forward_list<Object*> moveable;
static std::forward_list<Object*> statics;
static std::forward_list<Object*> moved;

Object* createObjects(const char* name, int width, int height, int posX, int posY, float speed, float gravity, Sprite* sRend, bool isMovable);
#pragma once
#include <forward_list>
#include <vector>
#include <array>
#include <list>
#include "Object.h"

extern std::forward_list<Object*> objects; // List of objects
extern std::forward_list<Object*> moveable; // List of moveable objects
extern std::forward_list<Object*> statics; // List of static objects
extern std::forward_list<Object*> moved; // List of objects that have moved in game

Object* createObjects(const char* name, int width, int height, float posX, float posY, float speed, float jumpSpeed, float gravity, Sprite* sRend, bool isMovable); // Create objects and assign them to their lists
std::list<std::list<Object*>> checkCollisions(); // Checks list of moved objects against objects and returns collisions in the format [Collider, Collidee]
void updateObjects(float deltaTime); //Updates all objects
void destroyObjects(); //Destroys all objects
void drawSprites(SDL_Renderer* renderer); //Draws all sprites
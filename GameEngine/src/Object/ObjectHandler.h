#pragma once
#include <forward_list>
#include <vector>
#include <array>
#include <list>
#include "Object.h"

extern std::list<Object*> objects; // List of objects
extern std::list<Object*> dynamicPlatforms; // List of dynamic platforms
extern std::forward_list<Object*> moveable; // List of moveable objects
extern std::forward_list<Object*> statics; // List of static objects
extern std::forward_list<Object*> moved; // List of objects that have moved in game

static bool freezePlayer;

// Pointer to this clients player
extern Object* player;
// Pointer to this clients platform
extern Object* platform;
// Pointer to the platform sprite
extern Sprite* platformSprite;

//call this to to set pointer to this client's player 
void setPlayer(Object* player);
//call this to to get pointer to this client's player 
Object* getPlayer();
//call this to to set pointer to this client's player 
void setPlatform(Object* platform);
//call this to to get pointer to this client's player 
Object* getPlatform();
//Sets the platform sprite so that server knows what to look for
void setPlatformSprite(Sprite* mainPlatform);
//Gets the platform sprite
Sprite* getPlatformSprite();

Object* createObjects(const char* name, int width, int height, float posX, float posY, bool isMovable, bool dynamicPlatform); // Create objects and assign them to their lists
std::list<std::list<Object*>> checkCollisions(); // Checks list of moved objects against objects and returns collisions in the format [Collider, Collidee]
void updateObjects(float deltaTime); //Updates all objects
void moveObjects(float distanceMoved, float deltaTime); //Moves all objects in the X direction by the inputed distanceMoved * deltaTime
void setSpawnPoint(Object* player, float posX, float posY); //Sets the players spawn point
void killPlayer(Object* player); //Resets the players position to the players spawn point
void teleportObjects(float offset); //Teleports all objects by an offset (in the X direction)
void teleportObject(Object* obj, float offset); //Teleports an object by an offset (in the X direction)
void teleportObjectY(Object* obj, float newPos); //Teleports an object to a new Y position
void destroyObjects(); //Destroys all objects
void drawSprites(SDL_Renderer* renderer); //Draws all sprites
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

//field values for new players to be set to
extern const char* playerName;
extern int playerWidth;
extern int playerHeight;
extern float playerPosX;
extern float playerPosY;
extern float playerSpeed;
extern float playerJumpspeed;
extern float playerGravity;
extern Sprite* playerSprite;
extern bool playerIsMovable;

static bool freezePlayer;

//call this to to set new player values
void setPlayer(const char* name, int width, int height, float posX, float posY, float speed, float jumpspeed, float gravity, Sprite* sprite, bool isMoveable);

Object* createObjects(const char* name, int width, int height, float posX, float posY, bool isMovable); // Create objects and assign them to their lists
std::list<std::list<Object*>> checkCollisions(); // Checks list of moved objects against objects and returns collisions in the format [Collider, Collidee]
void updateObjects(float deltaTime); //Updates all objects
void moveObjects(float distanceMoved, float deltaTime); //Moves all objects in the X direction by the inputed distanceMoved * deltaTime
void setSpawnPoint(Object* player, float posX, float posY); //Sets the players spawn point
void killPlayer(Object* player); //Resets the players position to the players spawn point
void destroyObjects(); //Destroys all objects
void drawSprites(SDL_Renderer* renderer); //Draws all sprites
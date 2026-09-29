#pragma once
#include "../Threads/Threads.h"
#include <atomic>

static bool gameRunning = true; //Controls if the game is running

void start(Sprite* playerSprite); //For the general starting behavior needed for the game engine

void update(); //For the general update behavior needed for the game engine

void end(); //For the general end behavior needed for the game engine
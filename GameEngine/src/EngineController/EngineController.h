#pragma once
#include "../Threads/Threads.h"

static bool running; //Controls if the game is running

void start(); //For the general starting behavior needed for the game engine

void update(); //For the general update behavior needed for the game engine

void end(); //For the general end behavior needed for the game engine
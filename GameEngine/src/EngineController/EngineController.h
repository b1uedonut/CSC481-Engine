#pragma once
#include "../Threads/Threads.h"
#include "../Server/Server.h"
#include "../IO/IO.h"
#include "../Event/EventManager.h"
#include <atomic>

static bool running = true; //Controls if the game is running

static SDL_Window* window; //The window the game is running in

const int WINDOW_WIDTH = 1920;  /*  Width of the game window to be created*/
const int WINDOW_HEIGHT = 1080; /*  Height of the game window to be created*/

SDL_Renderer* start(int argc, char* argv[1], std::function<void(Event*)> inputEventFunc, std::function<void(Object*, Object*)> collisionEventFunc); //For the general starting behavior needed for the game engine

void update(); //For the general update behavior needed for the game engine

void end(SDL_Renderer* renderer); //For the general end behavior needed for the game engine
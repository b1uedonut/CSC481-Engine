#pragma once
#include <zmq.hpp>
#include <cstddef>
#include <iostream>
#include <thread>
#include <string>
#include <chrono>
#include <list>
#include <mutex>
#include<sstream>
#include <atomic>

// variable for parameter to be used in context creation call
#define THREADS 1

typedef struct {
	int objectId;	
	float posX;
	float posY;
} Player;

extern int nextId;

extern std::list<Player*> currentPositions;


// Set to true by default; set to false when shutting down the application
extern std::atomic<bool> isRunning;

/*
* (Utilizes M4 code starter on moodle)
* reply_handler is called on when the user chooses the Request-Reply style communication for the server, in which
* the server listens for a client call, and when it occurs, the server responds, then closing the context upon finish
*/
void reply_handler();


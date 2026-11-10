#pragma once
#include <zmq.hpp>
#include <iostream>
#include <thread>
#include <string>
#include <chrono>
#include <sstream>
#include <format>
#include <cstring>
#include <mutex>
#include <unordered_set>
#include <algorithm>
#include <sstream>
#include <string>
#include <list>
#include "../Object/Object.h"
#include "../Object/ObjectHandler.h"
#include "../Server/Server.h"
#include "../Event/EventManager.h"

// definition for int parameter to be used in context creation call
# define THREADS 1
// definition for int type of object if it is a player
# define PLAYER 1
// definition for int type of object if it is a platform
# define PLATFORM 2

//mutex lock for handling objects list
extern std::mutex objectsListLock;

//global event pointer for client to hold a networked event to send to server
extern Event* currentEvent;

/*
* (Utilizes M4 code starter on moodle)
* request_client is called on when the user chooses the Request-Reply style communication for the client, in which
* the client sends a request to the server and the server responds with a message of its own.
*/
void request_client(Object *object, float* offset);

void onPlayerDeath(Event* event);

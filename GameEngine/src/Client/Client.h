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

// variable for parameter to be used in context creation call
# define THREADS 1

//mutex lock for handling objects list
extern std::mutex objectsListLock;

/*
* (Utilizes M4 code starter on moodle)
* request_client is called on when the user chooses the Request-Reply style communication for the client, in which
* the client sends a request to the server and the server responds with a message of its own.
*/
void request_client(Object *player);


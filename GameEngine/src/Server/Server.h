//#pragma once
//#include <zmq.hpp>
//#include <cstddef>
//#include <iostream>
//#include <thread>
//#include <string>
//#include <chrono>
//#include <list>
//#include <mutex>
//#include<sstream>
//#include <atomic>
//
//// variable for parameter to be used in context creation call
//#define THREADS 1
////player object to store object ids and positions
//typedef struct {
//	int objectId;	
//	float posX;
//	float posY;
//} Player;
//
////next id to assign object from server
//extern int nextId;
//
////list of currentPositions for server to edit
//extern std::list<Player*> currentPositions;
//
//
//// Set to true by default; set to false when shutting down the application (allows for server and client to properly shut down and run exit code)
//extern std::atomic<bool> isRunning;
//
///*
//* (Utilizes M4 code starter on moodle)
//* reply_handler is called on when the user chooses the Request-Reply style communication for the server, in which
//* the server listens for a client call, and when it occurs, the server responds, then closing the context upon finish
//*/
//void reply_handler();
#pragma once
#include <zmq.hpp>
#include <cstddef>
#include <iostream>
#include <thread>
#include <string>
#include <chrono>
#include <list>
#include <mutex>
#include <atomic>
#include <sstream>
#include <condition_variable>
#include "../Threads/Threads.h"

// definition for int parameter to be used in context creation call
#define THREADS 1
// definition for int type of object if it is a player
#define PLAYER 1
// definition for int type of object if it is a platform
#define PLATFORM 2

//server side object that stores server objects id and positions to send to clients on request
typedef struct {
    int objectId;
    float posX;
    float posY;
    int type;
    bool isHorizontal;
    float speed;
    int duration;
} ServerObject;

//next id for a new server object to be assigned
extern int nextId;
//list of current ServerObjects objects logged into server
extern std::list<ServerObject*> currentPositions;
//bool on whether server is currently running or not
extern std::atomic<bool> isRunning;
//mutex handling access to serverPositions list by and client/server thread instances
extern std::mutex serverPositionsMutex;

//method called on server start to run main networking code
void reply_handler();

//worker method for client server instance given context, endpoint, and id
void dedicatedClientWorker(zmq::context_t* context, std::string inprocEndpoint, int clientId);

//creates thread for client server instance and calls worker method
void runDedicatedClientThread(std::string tcpEndpoint, int clientId);

//server-side physics handling movement of dynamic platforms
void applyServerPhysics(ServerObject* obj, float forceX, float forceY, float magnitute);

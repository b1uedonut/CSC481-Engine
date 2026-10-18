#pragma once
#include <forward_list>
#include <thread>
#include <chrono>
#include <mutex>
#include <condition_variable>
#include <iostream>
#include <atomic>
#include "../Timeline/Timeline.h"
#include "../Physics/Physics.h"
#include "../EngineController/EngineController.h"
#include "../Object/ObjectHandler.h"
#include <zmq.hpp>

class Thread
{
    bool busy; // a member variable used to indicate thread "status"
    int i; // an identifier
    std::mutex* _mutex; // the object for mutual exclusion of execution
    std::condition_variable* _condition_variable; // for messaging between threads

public:
    //Thread(int i, Thread* other, std::mutex* _mutex, std::condition_variable* _condition_variable);

    void setThread(int i, std::mutex* _mutex, std::condition_variable* _condition_variable);

    void setBusy(bool isBusy); //Sets the current thread's busy bool

    bool isBusy(); //Returns if the current thread is busy

    bool getIsLeft(); //Gets whether or not the moving object should be moving left

    void setIsLeft(bool isMovingLeft); //Sets whether or not the moving object should be moving left

    void handlePhysicsThread(Object* obj, float forceX, float forceY, float magnitutde); //Runs apply Physics using the inputted parameters

    void movingObjectThread(Object* movingObj, int minX, int maxX, bool isXorY); //Handles a moving object

    //void dedicatedClientThread(zmq::context_t* context, std::string inprocEndpoint, int clientId);

};

static std::list<Thread*> threadPool; //A list of all out threads (Essentially the Thread Pool)
static std::mutex globalMutex; //A global mutex lock so we don't have issues with the lock getting deleted between functions
static std::condition_variable cv;

void runDedicatedClientThread(zmq::context_t* context, std::string inprocEndpoint, int clientId);
void runMovingObject(Object* movingObj, int minX, int maxX, bool isXorY); //Creates a thread to handle moving objects
void runHandlePhysics(Object* obj, float forceX, float forceY, float magnitutde); //Creates a thread to handle physics
void runServer(); //Runs a new server
void runClient(Object* player); //Runs a new client using the player object
void startThreads(); //Starts the ThreadPool and creates the Thread Objects
void endThreads(); //Ends the ThreadPool and frees the Thread Objetcs
#pragma once
#include <forward_list>
#include <thread>
#include <chrono>
#include <mutex>
#include <condition_variable>
#include <iostream>

#include "../Object/ObjectHandler.h"

class Thread
{
    bool busy; // a member variable used to indicate thread "status"
    int i; // an identifier
    Thread* other; // a reference to the "other" thread in this example
    std::mutex* _mutex; // the object for mutual exclusion of execution
    std::condition_variable* _condition_variable; // for messaging between threads

public:
    //Thread(int i, Thread* other, std::mutex* _mutex, std::condition_variable* _condition_variable);

    void setThread(int i, Thread* other, std::mutex* _mutex, std::condition_variable* _condition_variable);

    void setBusy(bool isBusy); //Sets the current thread's busy bool

    bool isBusy(); //Returns if the current thread is busy

    void runUpdateObjectThread(); //Runds update object on the current thread

    //void run();

};

static std::list<Thread*> threadList; //A list of all out threads (Essentially the Thread Pool)
static std::mutex globalMutex; //A global mutex lock so we don't have issues with the lock getting deleted between functions

void runUpdateObject(); //Handles creating a new thread to run update object
//void runThread(Thread* fe); //Does nothing as of now
void startThreads(); //Starts the ThreadPool and creates the Thread Objects
void endThreads(); //Ends the ThreadPool and frees the Thread Objetcs
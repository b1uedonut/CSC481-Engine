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
    Thread(int i, Thread* other, std::mutex* _mutex, std::condition_variable* _condition_variable);

    void setBusy();

    bool isBusy();

    void runUpdateObject();

    void run();

};

inline std::forward_list<Thread> threadList;

void runThread(Thread* fe);
void startThreads();
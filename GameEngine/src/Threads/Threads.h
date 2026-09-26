#pragma once
#include <forward_list>
#include <thread>
#include <chrono>
#include <mutex>
#include <condition_variable>
#include <iostream>

class ThreadPool
{
    bool busy; // a member variable used to indicate thread "status"
    int i; // an identifier
    ThreadPool* other; // a reference to the "other" thread in this example
    std::mutex* _mutex; // the object for mutual exclusion of execution
    std::condition_variable* _condition_variable; // for messaging between threads

public:
    ThreadPool(int i, ThreadPool* other, std::mutex* _mutex, std::condition_variable* _condition_variable);

    void setBusy();

    bool isBusy();

    void runUpdateObject();

    void run();

};

inline std::forward_list<ThreadPool> threadList;

void runThread(ThreadPool* fe);
void startThreads();
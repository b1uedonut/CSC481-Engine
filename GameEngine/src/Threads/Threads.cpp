#include "Threads.h"
#include "../Server/Server.h"

//Thread::Thread(int i, Thread* other, std::mutex* _mutex, std::condition_variable* _condition_variable)
//{
//    this->i = i; // set the id of this thread
//    if (i == 0)
//    {
//        busy = false;
//        this->other = NULL;
//    }
//    else
//    {
//        busy = false;
//        this->other = other;
//    }
//
//    this->_mutex = _mutex;
//    this->_condition_variable = _condition_variable;
//}

void Thread::setThread(int i, std::mutex* _mutex, std::condition_variable* _condition_variable) {
    this->i = i; // set the id of this thread
    this->busy = false;
    this->_mutex = _mutex;
    this->_condition_variable = _condition_variable;
}

Thread* getNewThread() {
    while (true) {
        std::cout << "getNewThread: searching...\n";
        for (Thread* t : threadList) {
            if (!t->isBusy()) {
                std::cout << "getNewThread: found available thread\n";
                t->setBusy(true);
                return t;
            }
        }
    }
    std::cout << "getNewThread: ALL THREADS BUSY\n";
}


bool Thread::isBusy()
{
    std::lock_guard<std::mutex> lock(*_mutex);  // this locks the mutuex until the variable goes out of scope (i.e., when the function returns in this case)
    return busy;
}

void Thread::setBusy(bool isBusy) {
    std::lock_guard<std::mutex> lock(*_mutex);
    busy = isBusy;
}

void Thread::handlePhysicsThread( Object* obj, float forceX, float forceY, float magnitutde) {
    std::lock_guard<std::mutex> lock(*_mutex);
    applyPhysics(obj, forceX, forceY, magnitutde);
}

bool moveLeft = true;

bool Thread::getIsLeft() {
    std::lock_guard<std::mutex> lock(*_mutex);
    return moveLeft;
}

void Thread::setIsLeft(bool isMovingLeft) {
    std::lock_guard<std::mutex> lock(*_mutex);
    moveLeft = isMovingLeft;
}

void Thread::movingObjectThread(Object* movingObj, int minX, int maxX) {
    if (movingObj->posX >= minX && getIsLeft()) {
        applyPhysics(movingObj, -1, 0, 25);
    }
    else if (movingObj->posX <= minX && moveLeft) {
        setIsLeft(false);
    }
    else if (movingObj->posX >= maxX && !moveLeft) {
        setIsLeft(true);
    }
    else {
        applyPhysics(movingObj, 1, 0, 25);
    }
}

void Thread::runServerThread() {
    reply_handler();
}


//void Thread::run()
//{
//    if (i == 0)
//    {
//        try
//        {
//            std::this_thread::sleep_for(std::chrono::milliseconds(4000));
//            { // anonymous inner block to manage scop of mutex lock 
//                std::unique_lock<std::mutex> cv_lock(*this->_mutex);
//                std::cout << "Thread " << i << " is done sleeping" << std::endl;
//                _condition_variable->notify_all();
//                std::cout << "Thread " << i << " is notifying with busy=" << busy << std::endl;
//            }
//            std::cout << "Thread " << i << " is sleeping" << std::endl;
//            std::this_thread::sleep_for(std::chrono::milliseconds(4000));
//            { // anonymous inner block to manage scop of mutex lock 
//                std::unique_lock<std::mutex> cv_lock(*this->_mutex);
//                _condition_variable->notify_all();
//                std::cout << "Thread " << i << " is notifying with busy=" << busy << std::endl;
//            }
//            std::cout << "Thread " << i << " is sleeping" << std::endl;
//            std::this_thread::sleep_for(std::chrono::milliseconds(4000));
//            { // anonymous inner block to manage scop of mutex lock 
//                std::unique_lock<std::mutex> cv_lock(*this->_mutex);
//                busy = !busy;
//                _condition_variable->notify_all();
//                std::cout << "Thread " << i << " is notifying with busy=" << busy << std::endl;
//                std::cout << "Thread " << i << " is FINISHED!" << std::endl;
//            }
//        }
//        catch (...)
//        {
//            std::cerr << "Thread " << i << " caught exception." << std::endl;
//        }
//    }
//    else // id == 1
//    {
//        while (other->isBusy())
//        {
//            std::cout << "Thread " << i << " is waiting!" << std::endl;
//            try
//            {
//                std::unique_lock<std::mutex> lock(*_mutex);
//                _condition_variable->wait(lock);
//                std::cout << "Thread " << i << " inside lock scope." << std::endl;
//            }
//            catch (...)
//            {
//                std::cerr << "Thread " << i << " caught exception." << std::endl;
//            }
//        }
//        std::cout << "Thread " << i << " is FINISHED!" << std::endl;
//    }
//}

///**
// * Wrapper function because threads can't take pointers to member functions.
// */
//void runThread(Thread* fe)
//{
//    fe->run();
//}

/**
 * Wrapper function for updateObject because threads can't take pointers to member functions.
 */

void wrapperHandlePhysics(Thread* newThread, Object* movingObj, float forceX, float forceY, float magnitutde) {
    newThread->handlePhysicsThread(movingObj, forceX, forceY, magnitutde);
}

void runHandlePhysics(Object* obj, float forceX, float forceY, float magnitutde) {
    Thread* newThread = getNewThread();
    std::thread thread(wrapperHandlePhysics, newThread, obj, forceX, forceY, magnitutde);
    thread.join();
    newThread->setBusy(false);
}

void wrapperRunMovingObject(Thread* newThread, Object* movingObj, int minX, int maxX) {
    newThread->movingObjectThread(movingObj, minX, maxX);
}

void runMovingObject(Object* movingObj, int minX, int maxX) {
    Thread* newThread = getNewThread();
    std::thread thread(wrapperRunMovingObject, newThread, movingObj, minX, maxX);
    thread.join();
    newThread->setBusy(false);
}

void wrapperRunServer(Thread* newThread) {
    SDL_Log("20\n");
    newThread->runServerThread();
}

void runServer() {
    std::thread serverThread(reply_handler);
    serverThread.detach();
}


void startThreads()
{
    std::condition_variable cv; //Does nothing as of now

    Thread* thread1 = (Thread*)malloc(sizeof(Thread));
    thread1->setThread(0, &globalMutex, &cv);
    threadList.push_front(thread1);

    Thread* thread2 = (Thread*)malloc(sizeof(Thread));
    thread2->setThread(1, &globalMutex, &cv);
    threadList.push_front(thread2);

    Thread* thread3 = (Thread*)malloc(sizeof(Thread));
    thread3->setThread(1, &globalMutex, &cv);
    threadList.push_front(thread3);

    Thread* thread4 = (Thread*)malloc(sizeof(Thread));
    thread4->setThread(1, &globalMutex, &cv);
    threadList.push_front(thread4);

    Thread* thread5 = (Thread*)malloc(sizeof(Thread));
    thread5->setThread(1, &globalMutex, &cv);
    threadList.push_front(thread5);

    //Continue if you want more threads
}

void endThreads() {
    for (Thread* t : threadList) {
        free(t);
    }
}
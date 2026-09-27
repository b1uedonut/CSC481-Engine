#include "Threads.h"
#include "../Timeline/Timeline.h"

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

void Thread::setThread(int i, Thread* other, std::mutex* _mutex, std::condition_variable* _condition_variable) {
    this->i = i; // set the id of this thread
    if (i == 0)
    {
        busy = false;
        this->other = NULL;
    }
    else
    {
        busy = false;
        this->other = other;
    }

    this->_mutex = _mutex;
    this->_condition_variable = _condition_variable;
}

Thread* getNewThread() {
    while (true) {
        bool threadIsBusy = threadList.front()->isBusy();
        if (!threadIsBusy) {
            threadList.front()->setBusy(true);
            return threadList.front();
        }
    }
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

void Thread::runUpdateObjectThread() {
    updateObjects(timeLineInstance.getDelta());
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
void wrapperRunUpdateObject(Thread* newThread) {
    newThread->runUpdateObjectThread();
}

void runUpdateObject() {
    Thread* newThread = getNewThread();
    std::thread thread(wrapperRunUpdateObject, newThread);
    thread.join();
    newThread->setBusy(false);
}

void startThreads()
{
    std::condition_variable cv; //Does nothing as of now

    Thread* thread1 = (Thread*)malloc(sizeof(Thread));
    thread1->setThread(0, NULL, &globalMutex, &cv);
    threadList.push_front(thread1);

    //Continue if you want more threads
}

void endThreads() {
    for (Thread* t : threadList) {
        free(t);
    }
}
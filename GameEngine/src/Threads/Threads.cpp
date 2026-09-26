#include "Threads.h"

class ThreadPool
{
    bool busy; // a member variable used to indicate thread "status"
    int i; // an identifier
    ThreadPool* other; // a reference to the "other" thread in this example
    std::mutex* _mutex; // the object for mutual exclusion of execution
    std::condition_variable* _condition_variable; // for messaging between threads

public:
    ThreadPool(int i, ThreadPool* other, std::mutex* _mutex, std::condition_variable* _condition_variable)
    {
        this->i = i; // set the id of this thread
        if (i == 0) 
        { 
            busy = true; 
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

    bool isBusy()
    {
        std::lock_guard<std::mutex> lock(*_mutex);  // this locks the mutuex until the variable goes out of scope (i.e., when the function returns in this case)
        return busy;
    }

    //void run()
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

};

/**
 * Wrapper function because threads can't take pointers to member functions.
 */
void runThread(ThreadPool* fe)
{
    //fe->run();
}

ThreadPool getNewThread() {
    while (true) {
        for (ThreadPool t : threadList) {
            if (!t.isBusy()) {
                return t;
            }
        }
    }
}

void start()
{
    // Mutex to handle locking, condition variable to handle notifications between threads
    std::mutex m;
    std::condition_variable cv;

    // Create thread objects
    ThreadPool t1(0, NULL, &m, &cv);
    ThreadPool t2(1, &t1, &m, &cv);

    threadList.push_front(t1);
    threadList.push_front(t2);

    // Start threads
    std::thread first(runThread, &t1);
    std::thread second(runThread, &t2);

    // Make sure both threads are complete before stopping main thread
    first.join();
    second.join();
}
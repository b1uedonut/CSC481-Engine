#include "Threads.h"
#include "../Server/Server.h"
#include "../Client/Client.h"

//Uses code from the ThreadExample

//Sets the threads fields
void Thread::setThread(int i, std::mutex* _mutex, std::condition_variable* _condition_variable) {
    this->i = i; // set the id of this thread
    this->busy = false;
    this->_mutex = _mutex;
    this->_condition_variable = _condition_variable;
}

//Gets a new thread from the thread pool
Thread* getNewThread() {
    while (true) {
        for (Thread* t : threadPool) {
            if (!t->isBusy()) {
                t->setBusy(true);
                return t;
            }
        }
    }
}


//Gets whether or not the thread is busy
bool Thread::isBusy() 
{
    std::lock_guard<std::mutex> lock(*_mutex);  // this locks the mutuex until the variable goes out of scope (i.e., when the function returns in this case)
    return busy;
}

//Sets the threads busy field
void Thread::setBusy(bool isBusy) {
    std::lock_guard<std::mutex> lock(*_mutex);
    busy = isBusy;
}

//Applys physics to an object
void Thread::handlePhysicsThread(Object* obj, float forceX, float forceY, float magnitutde) {
    //std::lock_guard<std::mutex> lock(*_mutex);
    applyPhysics(obj, forceX, forceY, magnitutde);
    this->setBusy(false);
}

bool moveLeft = true;

//Gets if the moving object should be going left
bool Thread::getIsLeft() {
    std::lock_guard<std::mutex> lock(*_mutex);
    return moveLeft;
}

//Sets the moveLeft field
void Thread::setIsLeft(bool isMovingLeft) {
    std::lock_guard<std::mutex> lock(*_mutex);
    moveLeft = isMovingLeft;
}

//Handles the moving object
void Thread::movingObjectThread(Object* movingObj, int min, int max, bool isXorY) {
    if (running && !isXorY) {
        if (movingObj->posX >= min && getIsLeft()) {
            applyPhysics(movingObj, -1, 0, 25);
        }
        else if (movingObj->posX <= min && moveLeft) {
            setIsLeft(false);
        }
        else if (movingObj->posX >= max && !moveLeft) {
            setIsLeft(true);
        }
        else {
            applyPhysics(movingObj, 1, 0, 25);
        }
    }
    else if (running) {
        if (movingObj->posY >= min && getIsLeft()) {
            applyPhysics(movingObj, 0, -1, 25);
        }
        else if (movingObj->posY <= min && moveLeft) {
            setIsLeft(false);
        }
        else if (movingObj->posY >= max && !moveLeft) {
            setIsLeft(true);
        }
        else {
            applyPhysics(movingObj, 0, 1, 25);
        }
    }

    this->setBusy(false);
}

//Wrapper function for handle physics
void wrapperHandlePhysics(Thread* newThread, Object* movingObj, float forceX, float forceY, float magnitutde) {
    newThread->handlePhysicsThread(movingObj, forceX, forceY, magnitutde);
}

//Creates a new thread to handle physics
void runHandlePhysics(Object* obj, float forceX, float forceY, float magnitutde) {
    Thread* newThread = getNewThread();
    std::thread thread(wrapperHandlePhysics, newThread, obj, forceX, forceY, magnitutde);
    thread.detach();
}

//Wrapper function for moving object
void wrapperRunMovingObject(Thread* newThread, Object* movingObj, int minX, int maxX, bool isXorY) {
    newThread->movingObjectThread(movingObj, minX, maxX, isXorY);
}

//Creates a new thread to run a moving object
void runMovingObject(Object* movingObj, int minX, int maxX, bool isXorY) {
    Thread* newThread = getNewThread();
    std::thread thread(wrapperRunMovingObject, newThread, movingObj, minX, maxX, isXorY);
    thread.detach();
}

//Runs the server on a new thread
void runServer() {
    std::thread serverThread(reply_handler);
    serverThread.detach();
}

//Runs the client on a new thread
void runClient(Object* player) {
    std::thread clientThread(request_client, player);
    clientThread.detach();
}

//Starts the thread pool
void startThreads()
{
    Thread* thread1 = (Thread*)malloc(sizeof(Thread));
    thread1->setThread(0, &globalMutex, &cv);
    threadPool.push_front(thread1);

    Thread* thread2 = (Thread*)malloc(sizeof(Thread));
    thread2->setThread(1, &globalMutex, &cv);
    threadPool.push_front(thread2);

    Thread* thread3 = (Thread*)malloc(sizeof(Thread));
    thread3->setThread(1, &globalMutex, &cv);
    threadPool.push_front(thread3); 

    Thread* thread4 = (Thread*)malloc(sizeof(Thread));
    thread4->setThread(1, &globalMutex, &cv);
    threadPool.push_front(thread4);

    Thread* thread5 = (Thread*)malloc(sizeof(Thread));
    thread5->setThread(1, &globalMutex, &cv);
    threadPool.push_front(thread5);

    //Continue if you want more threads
}

void destroyThread(Thread* t) {
    while (t->isBusy()) {
        //Wait
    }

    free(t);
}

//Ends the thread pool
void endThreads() {
    for (Thread* t : threadPool) {
        destroyThread(t);
    }
}

void Thread::dedicatedClientThread(zmq::context_t* context, std::string inprocEndpoint, int clientId) {
    //Create a req-rep socket for communication between server and client on given context
    zmq::socket_t worker_socket(*context, zmq::socket_type::rep);
    // Bind the socket to assigned endpoint for this client
    worker_socket.bind(inprocEndpoint);
    worker_socket.set(zmq::sockopt::rcvtimeo, 200); // 200ms recv timeout

    while (isRunning.load()) {
        // Recieve the message from the client in the socket
        zmq::message_t request;
        auto result = worker_socket.recv(request, zmq::recv_flags::none);

        if (!result) continue; // Timeout: loop back and re-check isRunning

        //string of request from client
        std::string request_str(static_cast<char*>(request.data()), request.size());
        // Strip trailing ';' if present, as we only need to delimit one entity unlike client. This allows us to delimit with a comma for all fields like client delimiting for entities
        if (!request_str.empty() && request_str.back() == ';') {
            request_str.pop_back();
        }

        //create string stream for the client request string
        std::stringstream ss(request_str);
        //std::stringstream ss(request_str);
        std::string idToken, xToken, yToken;

        //read in entity string up to next comma (no comma at end for y in actuality) and store in variable
        if (std::getline(ss, idToken, ',') &&
            std::getline(ss, xToken, ',') &&
            std::getline(ss, yToken)) {

            int retrievedId = std::stoi(idToken);
            float retrievedX = std::stof(xToken);
            float retrievedY = std::stof(yToken);

            {
                std::lock_guard<std::mutex> lock(serverPositionsMutex);
                //look for sent player
                bool playerFound = false;
                //if id is not -1 that signals new player
                if (retrievedId != -1) {
                    //look through players and update positions
                    for (Player* existingPlayer : currentPositions) {
                        if (existingPlayer->objectId == retrievedId) {
                            existingPlayer->posX = retrievedX;
                            existingPlayer->posY = retrievedY;
                            playerFound = true;
                            break;
                        }
                    }
                }
                //if player not found, create new player and assign server id
                if (!playerFound) {
                    Player* newPlayer = new Player();
                    newPlayer->objectId = nextId++;
                    newPlayer->posX = retrievedX;
                    newPlayer->posY = retrievedY;
                    currentPositions.push_front(newPlayer);
                }
            }
            
        }

        // Build game state payload
        std::string reply_str = "";
        {
            std::lock_guard<std::mutex> lock(serverPositionsMutex);
            for (const auto& pos : currentPositions) {
                reply_str += std::to_string(pos->objectId) + "," +
                    std::to_string(pos->posX) + "," +
                    std::to_string(pos->posY) + ";";
            }
        }

        zmq::message_t reply(reply_str.size());
        std::memcpy(reply.data(), reply_str.data(), reply_str.size());
        //send string of all player ids and positions
        worker_socket.send(reply, zmq::send_flags::none);
    }

    worker_socket.close();

    // Release thread back to threadPool when execution finishes
    this->setBusy(false);
}

// Wrapper matching wrapperHandlePhysics / wrapperRunMovingObject style
void wrapperDedicatedClient(Thread* newThread, zmq::context_t* context, std::string inprocEndpoint, int clientId) {
    newThread->dedicatedClientThread(context, inprocEndpoint, clientId);
}

// Global dispatcher fetching an idle thread from threadPool
void runDedicatedClientThread(zmq::context_t* context, std::string inprocEndpoint, int clientId) {
    Thread* newThread = getNewThread(); // Fetches idle Thread object from threadPool
    std::thread thread(wrapperDedicatedClient, newThread, context, inprocEndpoint, clientId);
    thread.detach();
}
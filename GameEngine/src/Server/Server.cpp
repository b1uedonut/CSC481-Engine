#include "Server.h"

int nextId = 0;
int nextPlatform = -2;
bool toRight = true;
int totalMoves = 0;
bool moveDown = true;
int totalMovesVertical = 0;
std::list<ServerObject*> currentPositions;
std::atomic<bool> isRunning{ true };
std::mutex serverPositionsMutex;
std::atomic<int> clientCounter{ 0 };

void dedicatedClientWorker(std::string tcpEndpoint, int assignedObjectId) {
    zmq::context_t worker_context(THREADS);
    zmq::socket_t worker_socket(worker_context, zmq::socket_type::rep);

    worker_socket.bind(tcpEndpoint);
    worker_socket.set(zmq::sockopt::rcvtimeo, 100);

    int timeoutCount = 0;
    const int MAX_TIMEOUTS = 5;

    {
        std::lock_guard<std::mutex> lock(serverPositionsMutex);
        ServerObject* preRegisteredObject = new ServerObject();
        preRegisteredObject->objectId = assignedObjectId;
        preRegisteredObject->posX = 0.0f;
        preRegisteredObject->posY = 0.0f;
        preRegisteredObject->type = PLAYER;
        currentPositions.push_front(preRegisteredObject);
    }

    while (isRunning.load()) {
        zmq::message_t request;
        auto result = worker_socket.recv(request, zmq::recv_flags::none);

        if (!result) {
            timeoutCount++;
            if (timeoutCount >= MAX_TIMEOUTS) {
                break;
            }
            continue;
        }

        timeoutCount = 0; 

        std::string request_str(static_cast<char*>(request.data()), request.size());
        if (!request_str.empty() && request_str.back() == ';') {
            request_str.pop_back();
        }

        std::stringstream ss(request_str);
        std::string idToken, xToken, yToken, typeToken;

        if (std::getline(ss, idToken, ',') &&
            std::getline(ss, xToken, ',') &&
            std::getline(ss, yToken, ',') &&
            std::getline(ss, typeToken)) {

            float retrievedX = std::stof(xToken);
            float retrievedY = std::stof(yToken);
            int retrievedType = std::stof(typeToken);

            {
                std::lock_guard<std::mutex> lock(serverPositionsMutex);
                for (ServerObject* existingPlayer : currentPositions) {
                    if (existingPlayer->objectId == assignedObjectId) {
                        existingPlayer->posX = retrievedX;
                        existingPlayer->posY = retrievedY;
                        existingPlayer->type = retrievedType;
                        break;
                    }
                }
            }
        }

        std::string reply_str = "";
        {
            std::lock_guard<std::mutex> lock(serverPositionsMutex);
            for (const auto& pos : currentPositions) {
                reply_str += std::to_string(pos->objectId) + "," +
                    std::to_string(pos->posX) + "," +
                    std::to_string(pos->posY) + "," +
                    std::to_string(pos->type) + ";";
            }
        }

        zmq::message_t reply(reply_str.size());
        std::memcpy(reply.data(), reply_str.data(), reply_str.size());
        worker_socket.send(reply, zmq::send_flags::none);
    }

    {
        std::lock_guard<std::mutex> lock(serverPositionsMutex);
        currentPositions.remove_if([assignedObjectId](ServerObject* p) {
            if (p->objectId == assignedObjectId) {
                delete p;
                return true;
            }
            return false;
            });
    }

    worker_socket.close();
    worker_context.close();
}

void reply_handler() {
    zmq::context_t context(THREADS);
    zmq::socket_t main_listener(context, zmq::socket_type::rep);
    main_listener.bind("tcp://*:5555");
    main_listener.set(zmq::sockopt::rcvtimeo, 100);

    int basePort = 5556;

    using clock = std::chrono::steady_clock;
    auto lastTime = clock::now();
    const std::chrono::microseconds targetFrameDuration(16666); // ~60 Hz (16.66ms)
    
    for (Object* obj : objects) {
        ServerObject* dynamicPlatform = new ServerObject();
        dynamicPlatform->objectId = nextPlatform--;
        dynamicPlatform->posX = obj->posX;
        dynamicPlatform->posY = obj->posY;
        dynamicPlatform->type = PLATFORM;
        if (hasComponent(obj, "isHorizontal")) {
            dynamicPlatform->isHorizontal = obj->getComponent<bool>("isHorizontal");
        }
        if (hasComponent(obj, "speed")) {
            dynamicPlatform->speed = obj->getComponent<float>("speed");
        }
        if (hasComponent(obj, "duration")) {
            dynamicPlatform->duration = obj->getComponent<int>("duration");
        }
        currentPositions.push_front(dynamicPlatform);
    }
    
    while (isRunning.load()) {
        auto now = clock::now();
        float deltaTime = std::chrono::duration<float>(now - lastTime).count();
        lastTime = now;
        {
            std::lock_guard<std::mutex> lock(serverPositionsMutex);
            for (ServerObject* serverObj : currentPositions) {
                if (serverObj->type == PLATFORM) {
                    if (serverObj->isHorizontal) {
                        if (toRight) {
                            applyServerPhysics(serverObj, 1, 0, serverObj->speed);
                        }
                        else {
                            applyServerPhysics(serverObj, -1, 0, serverObj->speed);
                        }
                        totalMoves++;
                        if (totalMoves >= serverObj->duration) {
                            totalMoves = 0;
                            if (toRight) {
                                toRight = false;
                            }
                            else {
                                toRight = true;
                            }
                        }
                    }
                    if (!serverObj->isHorizontal) {
                        if (moveDown) {
                            //in sdl down is pos
                            applyServerPhysics(serverObj, 0, 1, serverObj->speed);
                        }
                        else {
                            applyServerPhysics(serverObj, 0, -1, serverObj->speed);
                        }
                        totalMovesVertical++;
                        if (totalMovesVertical >= serverObj->duration) {
                            totalMovesVertical = 0;
                            if (moveDown) {
                                moveDown = false;
                            }
                            else {
                                moveDown = true;
                            }
                        }
                    }
                }
            }
        }

        zmq::message_t request;
        auto result = main_listener.recv(request, zmq::recv_flags::none);

        if (result) {
            std::string msg(static_cast<char*>(request.data()), request.size());
            if (msg == "CONNECT") {
                int assignedId = nextId++;
                int assignedPort = basePort + assignedId;

                std::string serverEndpoint = "tcp://*:" + std::to_string(assignedPort);
                std::string clientEndpoint = "tcp://localhost:" + std::to_string(assignedPort) + "," + std::to_string(assignedId);

                runDedicatedClientThread(serverEndpoint, assignedId);

                zmq::message_t reply(clientEndpoint.size());
                std::memcpy(reply.data(), clientEndpoint.data(), clientEndpoint.size());
                main_listener.send(reply, zmq::send_flags::none);
            }
        }
        auto frameTime = clock::now() - now;
        if (frameTime < targetFrameDuration) {
            std::this_thread::sleep_for(targetFrameDuration - frameTime);
        }
    }

    main_listener.close();
    context.close();
}

void runDedicatedClientThread(std::string tcpEndpoint, int clientId) {
    std::thread asyncThread([tcpEndpoint, clientId]() {
        dedicatedClientWorker(tcpEndpoint, clientId);
        });
    asyncThread.detach();
}

//Applys a force to an inputted object
void applyServerPhysics(ServerObject* obj, float forceX, float forceY, float magnitute) {
    float PosX = forceX * magnitute;
    float PosY = forceY * magnitute;

    //if (hasComponent(obj, "targetPosX")) {
    //	PosX += obj->getComponent<float>("targetPosX") - obj->posX;
    //	//PosX += (obj->targetPosX - obj->posX);
    //}
    //if (hasComponent(obj, "targetPosY")) {
    //	PosY += obj->getComponent<float>("targetPosY") - obj->posY;//Add the direction of the force to the direction of the target position
    //	//PosY += (obj->targetPosY - obj->posY);
    //}

    float mag = sqrtf((powf(PosX, 2) + powf(PosY, 2)));
    if (mag != 0) {
        PosX /= mag;
        PosY /= mag; //Get the unit vector of the addition
    }
    else {
        PosX = 0;
        PosY = 0;
    }

    PosX *= magnitute;
    PosY *= magnitute; //Multiply by the magnitude

    PosX += obj->posX; //The new X position we want to go to
    PosY += obj->posY; //The new Y position we want to go to

    obj->posX = PosX;
    obj->posY = PosY;

}
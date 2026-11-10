#include "Server.h"

//next id to be assigned to player
int nextId = 0;
//next id to be assigned to platform (starts at -2 to avoid issues with player initialization having a value of -1 before server assignement)
int nextPlatform = -2;
//bool tracking direction of horizontal server movement
bool toRight = true;
//int tracking total moves for horizontal server movement
int totalMoves = 0;
//bool tracking direction of vertical server movement
bool moveDown = true;
//int tracking total moves for vertical server movement
int totalMovesVertical = 0;
//current list of server objects
std::list<Object*> currentPositions;
//atomic bool for if server is running
std::atomic<bool> isRunning{ true };
//mutex for server objects
std::mutex serverPositionsMutex;
//atomic var for clients connected
std::atomic<int> clientCounter{ 0 };

void dedicatedClientWorker(std::string tcpEndpoint, int assignedObjectId) {
    //create context and socket using given endpoint
    zmq::context_t worker_context(THREADS);
    zmq::socket_t worker_socket(worker_context, zmq::socket_type::rep);

    worker_socket.bind(tcpEndpoint);
    worker_socket.set(zmq::sockopt::rcvtimeo, 100);

    int timeoutCount = 0;
    const int MAX_TIMEOUTS = 5;

    {
        //before checking for clients, add preregistered object to front of list
        std::lock_guard<std::mutex> lock(serverPositionsMutex);
        Object* preRegisteredObject = new Object("prereg", assignedObjectId, 64, 64, 0.0f, 0.0f);
        //preRegisteredObject->objectId = assignedObjectId;
        //preRegisteredObject->posX = 0.0f;
        //preRegisteredObject->posY = 0.0f;
        setComponent(preRegisteredObject, "type", PLAYER);
        //preRegisteredObject->type = PLAYER;
        currentPositions.push_front(preRegisteredObject);
    }

    while (isRunning.load()) {
        //check for message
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

        //check for empty string
        std::string request_str(static_cast<char*>(request.data()), request.size());
        if (!request_str.empty() && request_str.back() == ';') {
            request_str.pop_back();
        }

        //create string stream for request string from client to parse for id, xPos, yPos, type of object, event name and componenCount
        std::stringstream ss(request_str);
        std::string idToken, xToken, yToken, typeToken;

        if (std::getline(ss, idToken, ',') &&
            std::getline(ss, xToken, ',') &&
            std::getline(ss, yToken, ',') &&
            std::getline(ss, typeToken, ',')) {

            float retrievedX = std::stof(xToken);
            float retrievedY = std::stof(yToken);
            int retrievedType = std::stoi(typeToken);

            {
                //lock mutex and for each server object check for matching id and update position
                std::lock_guard<std::mutex> lock(serverPositionsMutex);
                for (Object* existingPlayer : currentPositions) {
                    if (existingPlayer->objectId == assignedObjectId) {
                        existingPlayer->posX = retrievedX;
                        existingPlayer->posY = retrievedY;
                        if (hasComponent(existingPlayer, "type")) {
                            setComponent(existingPlayer, "type", retrievedType);
                        }
                        //existingPlayer->type = retrievedType;
                        break;
                    }
                }
            }
        }
        //check for event appended to clinet message
        std::string eventName, componentCount;
        if (std::getline(ss, eventName, ',') &&
            std::getline(ss, componentCount, ',')) {
            int componentAmount = std::stoi(componentCount);

            //check for a certain component name and handle accordingly
            if (eventName == "Death") {
                std::string componentName;
                std::string componentValue;
                float spawnX = 100;
                float spawnY = 100;
                //handle components sent
                for (int i = 0; i < componentAmount; ++i) {
                    //retrieve components expected
                    if (std::getline(ss, componentName, ',') &&
                        std::getline(ss, componentValue, ',')) {
                        //in this case for death, retrieve spawn x and y values
                        if (componentName == "SpawnPointX") {
                            spawnX = stof(componentValue);
                        }
                        if (componentName == "SpawnPointY") {
                            spawnY = stof(componentValue);
                        }
                    }
                }
                {
                    //for death event, we want to set the matching player's position sent from client to their spawn on death 
                    std::lock_guard<std::mutex> lock(serverPositionsMutex);
                    for (const auto& pos : currentPositions) {
                        if (hasComponent(pos, "type") && pos->getComponent<int>("type") == PLAYER && pos->objectId == assignedObjectId) {
                            pos->posX = spawnX;
                            pos->posY = spawnY;
                        }   
                    }
                }
            }
        }

        std::string reply_str = "";
        {
            //create response string for client and append every server object, along with its id, x and y positions, and type
            std::lock_guard<std::mutex> lock(serverPositionsMutex);
            for (const auto& pos : currentPositions) {
                int type;
                if (hasComponent(pos, "type")) {
                    type = pos->getComponent<int>("type");
                }
                reply_str += std::to_string(pos->objectId) + "," +
                    std::to_string(pos->posX) + "," +
                    std::to_string(pos->posY) + "," +
                    std::to_string(type) + ";";
            }
        }
        //send message across socket
        zmq::message_t reply(reply_str.size());
        std::memcpy(reply.data(), reply_str.data(), reply_str.size());
        worker_socket.send(reply, zmq::send_flags::none);
    }

    {
        //lock mutex for server objects and remove player from server objects if no longer connected
        std::lock_guard<std::mutex> lock(serverPositionsMutex);
        currentPositions.remove_if([assignedObjectId](Object* p) {
            if (p->objectId == assignedObjectId) {
                delete p;
                return true;
            }
            return false;
            });
    }
    //close socket upon disconnect
    worker_socket.close();
    worker_context.close();
}

void reply_handler() {
    //create main context andsocket for listening for clients
    zmq::context_t context(THREADS);
    zmq::socket_t main_listener(context, zmq::socket_type::rep);
    main_listener.bind("tcp://*:5555");
    main_listener.set(zmq::sockopt::rcvtimeo, 100);

    //set base starting port for clients
    int basePort = 5556;

    //initialize clock for logic to cap server at 60hz
    using clock = std::chrono::steady_clock;
    auto lastTime = clock::now();
    const std::chrono::microseconds targetFrameDuration(16666); // ~60 Hz (16.66ms)
    
    //before listening for clients, take any object in objects list (which all are dynamic platforms), and create a server object with PLATFORM type, setting its 
    //custom values for movement type though components
    {
        //before checking for clients, add preregistered object to front of list
        std::lock_guard<std::mutex> lock(serverPositionsMutex);
        for (Object* obj : objects) {
            //Object* dynamicPlatform = new Object("platform", nextPlatform--, );
            //dynamicPlatform->objectId = nextPlatform--;
            //dynamicPlatform->posX = obj->posX;
            //dynamicPlatform->posY = obj->posY;
            //dynamicPlatform->type = PLATFORM;
            //if (hasComponent(obj, "isHorizontal")) {
            //    dynamicPlatform->isHorizontal = obj->getComponent<bool>("isHorizontal");
            //}
            //if (hasComponent(obj, "speed")) {
            //    dynamicPlatform->speed = obj->getComponent<float>("speed");
            //}
            //if (hasComponent(obj, "duration")) {
            //    dynamicPlatform->duration = obj->getComponent<int>("duration");
            //}
            obj->objectId = nextPlatform--;
            currentPositions.push_front(obj);
        }
    }
    while (isRunning.load()) {
        //begin clock for server hz cap
        auto now = clock::now();
        float deltaTime = std::chrono::duration<float>(now - lastTime).count();
        lastTime = now;
        {
            //take server objects lock and for every platform calculate and apply the physics to move the plaform
            std::lock_guard<std::mutex> lock(serverPositionsMutex);
            for (Object* serverObj : currentPositions) {
                if (hasComponent(serverObj, "type") && serverObj->getComponent<int>("type") == PLATFORM) {
                    float speed = 1;
                    if (hasComponent(serverObj, "speed")) {
                        speed = serverObj->getComponent<float>("speed");
                    }
                    int duration = 300;
                    if (hasComponent(serverObj, "duration")) {
                        duration = serverObj->getComponent<int>("duration");
                    }
                    int movementType = 0;
                    if (hasComponent(serverObj, "isHorizontal")) {
                        if (serverObj->getComponent<bool>("isHorizontal")) {
                            movementType = 1;
                        }
                        if (!serverObj->getComponent<bool>("isHorizontal")) {
                            movementType = 2;
                        }
                    }

                    if (movementType == 1) {
                        if (toRight) {

                            applyServerPhysics(serverObj, 1, 0, speed);
                        }
                        else {
                            applyServerPhysics(serverObj, -1, 0, speed);
                        }
                        
                        totalMoves++;
                        if (totalMoves >= duration) {
                            totalMoves = 0;
                            if (toRight) {
                                toRight = false;
                            }
                            else {
                                toRight = true;
                            }
                        }
                    }
                    if (movementType == 2) {
                        if (moveDown) {
                            //in sdl down is pos
                            applyServerPhysics(serverObj, 0, 1, speed);
                        }
                        else {
                            applyServerPhysics(serverObj, 0, -1, speed);
                        }
                        totalMovesVertical++;
                        if (totalMovesVertical >= duration) {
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
        //listen for a client request
        zmq::message_t request;
        auto result = main_listener.recv(request, zmq::recv_flags::none);

        if (result) {
            //once we have a client request with message CONNECT, assign the client a dedicated port to bind to and id for the client/player 
            std::string msg(static_cast<char*>(request.data()), request.size());
            if (msg == "CONNECT") {
                int assignedId = nextId++;
                int assignedPort = basePort + assignedId;

                //endpoint to connect to as server and client
                std::string serverEndpoint = "tcp://*:" + std::to_string(assignedPort);
                std::string clientEndpoint = "tcp://localhost:" + std::to_string(assignedPort) + "," + std::to_string(assignedId);

                //run client aand server port instance on a separate thread
                runDedicatedClientThread(serverEndpoint, assignedId);

                //reply with endpoint for client to connect to for unique instance with serevr
                zmq::message_t reply(clientEndpoint.size());
                std::memcpy(reply.data(), clientEndpoint.data(), clientEndpoint.size());
                main_listener.send(reply, zmq::send_flags::none);
            }
        }
        //end clock for hz cap this iteration
        auto frameTime = clock::now() - now;
        if (frameTime < targetFrameDuration) {
            std::this_thread::sleep_for(targetFrameDuration - frameTime);
        }
    }
    //close server context and socket on close
    main_listener.close();
    context.close();
}

//create a new thread for unique client and server to interactaction on given port
void runDedicatedClientThread(std::string tcpEndpoint, int clientId) {
    std::thread asyncThread([tcpEndpoint, clientId]() {
        dedicatedClientWorker(tcpEndpoint, clientId);
        });
    asyncThread.detach();
}

//Applys a force to an inputted server object
void applyServerPhysics(Object* obj, float forceX, float forceY, float magnitute) {
    float PosX = forceX * magnitute;
    float PosY = forceY * magnitute;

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
//#include "Server.h"
//
//// variable for parameter to be used in context creation call
//#define THREADS 1
//
////next id to assign new object
//int nextId = 0;
////list of server stored players
//std::list<Player*> currentPositions;
////atomic bool for server close handling 
//std::atomic<bool> isRunning{ true };
////mutex for handling list of currentPositions
//std::mutex serverPositionsMutex;
//
//
//void reply_handler() {
//    // Create the context with appropriate number of threads
//    zmq::context_t context(THREADS);
//
     //Create a req-rep socket for communication
//    zmq::socket_t responder(context, zmq::socket_type::rep);
//    
//    // Set receive timeout so recv() unblocks every 500ms to check isRunning
//    responder.set(zmq::sockopt::rcvtimeo, 10);
//    // Bind the socket to a local host port(same as client's)
//    responder.bind("tcp://*:5555");
//
//    const auto FRAME_DURATION = std::chrono::milliseconds(50); // 20 Hz (1000ms / 20)
//
//    //while server running load
//    while (isRunning.load()) {
//        // Recieve the message from the client in the socket
//        zmq::message_t request;
//        auto frameStart = std::chrono::steady_clock::now();
//      
//            auto result = responder.recv(request, zmq::recv_flags::none);
//            //if the result is valid
//            if (result) {
//                //lock server positions list mutex since we will be editing it
//                std::lock_guard<std::mutex> lock(serverPositionsMutex);
//
//
//                //string of request from client
//                std::string request_str(static_cast<char*>(request.data()), request.size());
//
                //// Strip trailing ';' if present, as we only need to delimit one entity unlike client. This allows us to delimit with a comma for all fields like client delimiting for entities
                //if (!request_str.empty() && request_str.back() == ';') {
                //    request_str.pop_back();
                //}

                ////create string stream for the client request string
                //std::stringstream ss(request_str);

                ////initialize tokens for storing delimited fields
                //std::string idToken, xToken, yToken;

                ////read in entity string up to next comma (no comma at end for y in actuality) and store in variable
                //if (std::getline(ss, idToken, ',') &&
                //    std::getline(ss, xToken, ',') &&
                //    std::getline(ss, yToken)) {

                //    //store read in values in variables
                //    int retrievedId = std::stoi(idToken);
                //    float retrievedX = std::stof(xToken);
                //    float retrievedY = std::stof(yToken);

                    ////look for sent player
                    //bool playerFound = false;
                    ////if id is not -1 that signals new player
                    //if (retrievedId != -1) {
                    //    //look through players and update positions
                    //    for (Player* existingPlayer : currentPositions) {
                    //        if (existingPlayer->objectId == retrievedId) {
                    //            existingPlayer->posX = retrievedX;
                    //            existingPlayer->posY = retrievedY;
                    //            playerFound = true;
                    //            break;
                    //        }
                    //    }
                    //}
                    //if player not found, create new player and assign server id
                    //if (!playerFound) {
                    //    Player* newPlayer = new Player();
                    //    newPlayer->objectId = nextId++;
                    //    newPlayer->posX = retrievedX;
                    //    newPlayer->posY = retrievedY;
                    //    currentPositions.push_front(newPlayer);
                    //}
                //}

                //// build string for response of all listed Player objects in format expected (id, xPos, yPos)
                //std::string reply_str = "";
                //for (const auto& pos : currentPositions) {
                //    reply_str += std::to_string(pos->objectId) + "," +
                //        std::to_string(pos->posX) + "," +
                //        std::to_string(pos->posY) + ";";
                //}

                //zmq::message_t reply(reply_str.size());
                //std::memcpy(reply.data(), reply_str.data(), reply_str.size());
                ////send string of all player ids and positions
                //responder.send(reply, zmq::send_flags::none);
//            }
//           
//       
//    }
//

//    // Close the socket and context after use
//    responder.close();
//    context.close();
//    {
//        std::lock_guard<std::mutex> lock(serverPositionsMutex);
//        //upon client close, destroy list of pointers to objects, then clear list
//        for (Player* player : currentPositions) {
//            delete(player);
//        }
//        currentPositions.clear();
//    }
//}

#include "Server.h"

// variable for parameter to be used in context creation call
#define THREADS 1

int nextId = 0;
std::list<Player*> currentPositions;
std::atomic<bool> isRunning{ true };
std::mutex serverPositionsMutex;
std::atomic<int> clientCounter{ 0 };

void dedicatedClientWorker(std::string tcpEndpoint, int clientId) {
    // Create an isolated context per thread or use a shared one
    zmq::context_t worker_context(1);
    zmq::socket_t worker_socket(worker_context, zmq::socket_type::rep);

    // Bind to the unique TCP port (e.g., "tcp://*:5556")
    worker_socket.bind(tcpEndpoint);
    worker_socket.set(zmq::sockopt::rcvtimeo, 200); // 200ms recv timeout

    while (isRunning.load()) {
        zmq::message_t request;
        auto result = worker_socket.recv(request, zmq::recv_flags::none);

        if (!result) continue; // Timeout: loops back and checks isRunning

        std::string request_str(static_cast<char*>(request.data()), request.size());

        if (!request_str.empty() && request_str.back() == ';') {
            request_str.pop_back();
        }

        std::stringstream ss(request_str);
        std::string idToken, xToken, yToken;

        if (std::getline(ss, idToken, ',') &&
            std::getline(ss, xToken, ',') &&
            std::getline(ss, yToken)) {

            int retrievedId = std::stoi(idToken);
            float retrievedX = std::stof(xToken);
            float retrievedY = std::stof(yToken);

            {
                std::lock_guard<std::mutex> lock(serverPositionsMutex);
                bool playerFound = false;
                if (retrievedId != -1) {
                    for (Player* existingPlayer : currentPositions) {
                        if (existingPlayer->objectId == retrievedId) {
                            existingPlayer->posX = retrievedX;
                            existingPlayer->posY = retrievedY;
                            playerFound = true;
                            break;
                        }
                    }
                }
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
        worker_socket.send(reply, zmq::send_flags::none);
    }

    worker_socket.close();
    worker_context.close();
}


void reply_handler() {
    zmq::context_t context(1);
    zmq::socket_t main_listener(context, zmq::socket_type::rep);
    main_listener.bind("tcp://*:5555");
    main_listener.set(zmq::sockopt::rcvtimeo, 100);

    // Starting port for dedicated client threads
    int basePort = 5556;

    while (isRunning.load()) {
        zmq::message_t request;
        auto result = main_listener.recv(request, zmq::recv_flags::none);

        if (result) {
            std::string msg(static_cast<char*>(request.data()), request.size());
            if (msg == "CONNECT") {
                int id = ++clientCounter;
                int assignedPort = basePort + id;

                // Server binds to all interfaces for this port
                std::string serverEndpoint = "tcp://*:" + std::to_string(assignedPort);
                // Response sent back to client telling it to connect to localhost on assigned port
                std::string clientEndpoint = "tcp://localhost:" + std::to_string(assignedPort);

                // Spawns worker thread listening on tcp://*:5557, tcp://*:5558, etc.
                runDedicatedClientThread(serverEndpoint, id);

                zmq::message_t reply(clientEndpoint.size());
                std::memcpy(reply.data(), clientEndpoint.data(), clientEndpoint.size());
                main_listener.send(reply, zmq::send_flags::none);
            }
        }
    }

    main_listener.close();
    context.close();

    {
        std::lock_guard<std::mutex> lock(serverPositionsMutex);
        for (Player* player : currentPositions) {
            delete player;
        }
        currentPositions.clear();
    }
}
void runDedicatedClientThread(std::string tcpEndpoint, int clientId) {
    std::thread asyncThread([tcpEndpoint, clientId]() {
        dedicatedClientWorker(tcpEndpoint, clientId);
        });
    asyncThread.detach();
}
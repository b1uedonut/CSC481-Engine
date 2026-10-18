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

//next id to assign new object
int nextId = 0;
//list of server stored players
std::list<Player*> currentPositions;
//atomic bool for server close handling 
std::atomic<bool> isRunning{ true };
//mutex for handling list of currentPositions
std::mutex serverPositionsMutex;
//counter tracking number of clients for unique endpoint creation
std::atomic<int> clientCounter{ 0 };

void reply_handler() {
    // Create the context with appropriate number of threads
    zmq::context_t context(THREADS);
    // Create a req-rep socket for communication initialially to set client server endpoint
    zmq::socket_t main_listener(context, zmq::socket_type::rep);
    //bind to main socket 
    main_listener.bind("tcp://*:5555");
    //set 100ms timeout for graceful shutdown
    main_listener.set(zmq::sockopt::rcvtimeo, 100);
    //while server is running
    while (isRunning.load()) {
        zmq::message_t request;
        //recieve message from clinet
        auto result = main_listener.recv(request, zmq::recv_flags::none);
        //if result is not empty
        if (result) {
            //turn message into string
            std::string msg(static_cast<char*>(request.data()), request.size());
            //if the message from teh client is CONNECT, increment client counter and assign unique endpoint for client to connect to
            if (msg == "CONNECT") {
                int id = ++clientCounter;
                std::string endpoint = "inproc://client_" + std::to_string(id);

                // Dispatch server read and right for client to thread pool worker method
                runDedicatedClientThread(&context, endpoint, id);

                // Send assigned inproc endpoint back to the client
                zmq::message_t reply(endpoint.size());
                std::memcpy(reply.data(), endpoint.data(), endpoint.size());
                main_listener.send(reply, zmq::send_flags::none);
            }
        }
    }
    //close context and socket on server close
    main_listener.close();
    context.close();

    {
        std::lock_guard<std::mutex> lock(serverPositionsMutex);
        for (Player* player : currentPositions) {
            delete(player);
        }
        currentPositions.clear();
    }
}

void dedicatedClientThread(zmq::context_t* context, std::string inprocEndpoint, int clientId) {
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

}

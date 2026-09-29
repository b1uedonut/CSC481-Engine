#include "Server.h"

// variable for parameter to be used in context creation call
#define THREADS 1

int nextId = 0;
std::list<Player*> currentPositions;
std::atomic<bool> isRunning{ true };

void reply_handler() {
    // Create the context with appropriate number of threads
    zmq::context_t context(THREADS);

    // Create a req-rep socket for communication
    zmq::socket_t responder(context, zmq::socket_type::rep);
    
    // Set receive timeout so recv() unblocks every 500ms to check isRunning
    responder.set(zmq::sockopt::rcvtimeo, 500);
    // Bind the socket to a local host port(same as client's)
    responder.bind("tcp://*:5555");

    while (isRunning.load()) {
        // Recieve the message from the client in the socket
        zmq::message_t request;

        // Non-blocking wait: throws or returns empty on timeout
        try {
            auto result = responder.recv(request, zmq::recv_flags::none);
            if (!result) {
                // Timeout reached, loop back to check isRunning
                continue;
            }
        }
        catch (const zmq::error_t& e) {
            if (e.num() == EAGAIN) {
                continue; // Timeout triggered
            }
            break; // Other ZMQ error
        }

        //string of request from client
        std::string request_str(static_cast<char*>(request.data()), request.size());

        // Strip trailing ';' if present, as we only need to delimit one entity unlike client. This allows us to delimit with a comma for all fields like client delimiting for entities
        if (!request_str.empty() && request_str.back() == ';') {
            request_str.pop_back();
        }

        //create string stream for the client request string
        std::stringstream ss(request_str);

        //initialize tokens for storing delimited fields
        std::string idToken, xToken, yToken;

        //read in entity string up to next comma (no comma at end for y in actuality) and store in variable
        if (std::getline(ss, idToken, ',') &&
            std::getline(ss, xToken, ',') &&
            std::getline(ss, yToken)) {

            //store read in values in variables
            int retrievedId = std::stoi(idToken);
            float retrievedX = std::stof(xToken);
            float retrievedY = std::stof(yToken);

            //bool for is player was found
            bool playerFound = false;
            //for each existing player in current players, look for matching id
            for (Player* existingPlayer : currentPositions) {
                //if found, set boolean to true, set values, and break from for loop
                if (existingPlayer->objectId == retrievedId) {
                    existingPlayer->posX = retrievedX;
                    existingPlayer->posY = retrievedY;
                    playerFound = true;
                    break;
                }
            }

            //if player was never found, create a pointer to a new player object using getPlayer in ObjectHandler and push_back to currentPlayers
            if (!playerFound) {
                Player* newPlayer = new Player();
                newPlayer->objectId = nextId;
                newPlayer->posX = retrievedX;
                newPlayer->posY = retrievedY;
                currentPositions.push_back(newPlayer); //Construct a new player object
                nextId++;
            }
        }

        // build string for response of all listed Player objects in format expected (id, xPos, yPos)
        std::string reply_str = "";
        for (const auto& pos : currentPositions) {
            reply_str += std::to_string(pos->objectId) + "," +
                std::to_string(pos->posX) + "," +
                std::to_string(pos->posY) + ";";
        }

        zmq::message_t reply(reply_str.size());
        std::memcpy(reply.data(), reply_str.data(), reply_str.size());
        responder.send(reply, zmq::send_flags::none);
    }

    // Close the socket and context after use
    responder.close();
    context.close();

    //upon client close, destroy list of pointers to objects, then clear list
    for (Player* player : currentPositions) {
        delete(player);
    }
    currentPositions.clear();
}

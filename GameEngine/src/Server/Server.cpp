#include "Server.h"

// variable for parameter to be used in context creation call
#define THREADS 1

int nextId = 0;
std::list<Player*> currentPositions;

void reply_handler() {
    printf("serverStart\n");
    // Create the context with appropriate number of threads
    zmq::context_t context(THREADS);

    printf("context\n");

    // Create a req-rep socket for communication
    zmq::socket_t responder(context, zmq::socket_type::rep);
    
    printf("server create socket\n");
    
    responder.bind("tcp://*:5555");

    printf("server bind\n");
    // Bind the socket to a local host port(same as client's)
    while (true) {
        printf("serverWhile\n");
        // Recieve the message from the client in the socket
        zmq::message_t request;

        printf("31\n");
        //check that we actually recieved a message
        auto result = responder.recv(request, zmq::recv_flags::none);

        printf("32\n");
        //if not continue to next iteration of while loop, recieving and checking next request
        if (!result) continue;

        printf("33\n");

        //string of request from client
        std::string request_str(static_cast<char*>(request.data()), request.size());

        printf("34\n");

        // Strip trailing ';' if present, as we only need to delimit one entity unlike client. This allows us to delimit with a comma for all fields like client delimiting for entities
        if (!request_str.empty() && request_str.back() == ';') {
            request_str.pop_back();
        }

        printf("35\n");

        //create string stream for the client request string
        std::stringstream ss(request_str);

        printf("36\n");
        //initialize tokens for storing delimited fields
        std::string idToken, xToken, yToken;

        printf("37\n");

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

        printf("38\n");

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

    printf("39\n");
    // Close the socket and context after use
    responder.close();
    context.close();

    printf("40\n");

    //upon client close, destroy list of pointers to objects, then clear list
    for (Player* player : currentPositions) {
        delete(player);
    }
    currentPositions.clear();
}

#include"Client.h"
#include <zmq.hpp>

std::list<Object*> currentPlayers;
std::string request_client(Object *player) {
    // Create the context with appropriate number of threads
    zmq::context_t context(THREADS);
    // create a req-rep socket for communication
    zmq::socket_t requester(context, zmq::socket_type::req);
    requester.connect("tcp://localhost:5555");
    // bind the socket to a local host port(same as server's)
    while (true) {
        printf("clientWhile\n");
        // String to send as request to the server
        float xCoord = player->posX;
        float yCoord = player->posY;
        //unique player object id. needs to be initialized to negative one so it does not match a server id, then when returned that object id from server is official one
        int id = player->objectId;

        printf("13\n");
        std::string toServer = std::format("{},{},{};", id, xCoord, yCoord);
       
        printf("14\n");
        zmq::message_t request(toServer.size());

        printf("15\n");
        memcpy(request.data(), toServer.data(), toServer.size());

        printf("16\n");
        requester.send(request, zmq::send_flags::none);

        printf("17\n");

        // Create a zmq message with the above string 
        zmq::message_t reply;

        printf("18\n");
        // Recieve message from the socket and print to console
        auto result = requester.recv(reply, zmq::recv_flags::none);

        printf("19\n");
        if (result) {
            printf("20\n");
            std::string reply_str(static_cast<char*>(reply.data()), reply.size());
            //create string stream for delimeiter to separate player entities
            std::stringstream ss(reply_str);
            //current entity
            std::string entity_str;

            // Split reply string by ';' delimiter for each player entity
            while (std::getline(ss, entity_str, ';')) {
                printf("21\n");
                //if the entity string from getline is empty, continue and read in next entity (stuff up to next ;)
                if (entity_str.empty()) continue;

                //create string stream for this entity to separate and "delimit" each field 
                std::stringstream entity_ss(entity_str);
                //initialize tokens for storing delimited fields
                std::string idToken, xToken, yToken;

                //read in entity string up to next comma (no comma at end for y in actuality) and store in variable
                if (std::getline(entity_ss, idToken, ',') &&
                    std::getline(entity_ss, xToken, ',') &&
                    std::getline(entity_ss, yToken)) {

                    //store read in values in variables
                    int retrievedId = std::stoi(idToken);
                    float retrievedX = std::stof(xToken);
                    float retrievedY = std::stof(yToken);

                    //bool for is player was found
                    bool playerFound = false;
                    //for each existing player in current players, look for matching id
                    for (Object* existingPlayer : currentPlayers) {
                        //if found, set boolean to true, set values, and break from for loop
                        if (existingPlayer->objectId == retrievedId) {
                            existingPlayer->posX = retrievedX;
                            existingPlayer->posY = retrievedY;
                            playerFound = true;
                            break;
                        }
                    }

                    if (!playerFound) {
                        //if player id wasn't assigned yet, find returned player with matching position and assign id to local player object
                        if (player->objectId == -1 && player->posX == retrievedX && player->posY == retrievedY ) {
                                player->objectId = retrievedId;
                                currentPlayers.push_back(player);
                        }
                        else {
                            //if player was never found, create a pointer to a new player object using getPlayer in ObjectHandler and push_back to currentPlayers
                            Object* newPlayer = getPlayer();
                            newPlayer->objectId = retrievedId;
                            newPlayer->posX = retrievedX;
                            newPlayer->posY = retrievedY;
                            currentPlayers.push_back(newPlayer);
                        }

                    }
                }
            }
           
        }
        //prevention for thread throttling
        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }
    // Close the socket and context after use
    requester.close();
    context.close();

    //upon client close, destroy list of pointers to objects, then clear list
    for (Object* player : currentPlayers) {
        destroyObject(player);
    }
    currentPlayers.clear();

}


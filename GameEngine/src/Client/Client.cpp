//#include"Client.h"
//#include <zmq.hpp>
//
////std::list<Object*> currentPlayers;
//std::mutex objectsListLock;
//void request_client(Object *player) {
//    // Create the context with appropriate number of threads
//    zmq::context_t context(THREADS);
//    // create a req-rep socket for communication
//    zmq::socket_t requester(context, zmq::socket_type::req);
//
//    //timeout on client to prevent hang on shutdown
//    requester.set(zmq::sockopt::rcvtimeo, 500);
//    requester.connect("tcp://localhost:5555");
//    // bind the socket to a local host port(same as server's)
//    while (isRunning.load()) {
//        // String to send as request to the server
//        float xCoord = player->posX;
//        float yCoord = player->posY;
//        //unique player object id. needs to be initialized to negative one so it does not match a server id, then when returned that object id from server is official one
//        int id = player->objectId;
//
//        //convert field to string for server message
//        std::string toServer = std::format("{},{},{};", id, xCoord, yCoord);
//       
//        zmq::message_t request(toServer.size());
//
//        memcpy(request.data(), toServer.data(), toServer.size());
//
//        //send message to server
//        requester.send(request, zmq::send_flags::none);
//
//        // Create a zmq message with the above string 
//        zmq::message_t reply;
//
//        // Recieve message from the socket and print to console
//        auto result = requester.recv(reply, zmq::recv_flags::none);
//
//        //if result from server is empty
//        if (!result) {
//            // Receive timed out or failed. Close and recreate socket to reset ZMQ REQ state
//            requester.close();
//            requester = zmq::socket_t(context, zmq::socket_type::req);
//            requester.set(zmq::sockopt::rcvtimeo, 500);
//            requester.connect("tcp://localhost:5555");
//            std::this_thread::sleep_for(std::chrono::milliseconds(16));
//            continue;
//        }
//
//
//            std::string reply_str(static_cast<char*>(reply.data()), reply.size());
            //create string stream for delimeiter to separate player entities
            //std::stringstream ss(reply_str);
            //current entity
            //std::string entity_str;
//
//            // Split reply string by ';' delimiter for each player entity
            //while (std::getline(ss, entity_str, ';')) {
            //    //if the entity string from getline is empty, continue and read in next entity (stuff up to next ;)
            //    if (entity_str.empty()) continue;

            //    //create string stream for this entity to separate and "delimit" each field 
            //    std::stringstream entity_ss(entity_str);
            //    //initialize tokens for storing delimited fields
            //    std::string idToken, xToken, yToken;

            //    //read in entity string up to next comma (no comma at end for y in actuality) and store in variable
            //    if (std::getline(entity_ss, idToken, ',') &&
            //        std::getline(entity_ss, xToken, ',') &&
            //        std::getline(entity_ss, yToken)) {

            //        //store read in values in variables
            //        int retrievedId = std::stoi(idToken);
            //        float retrievedX = std::stof(xToken);
            //        float retrievedY = std::stof(yToken);
            //        
            //        {
            //            //take mutex lock for handling objects list to prevent race conditions with threads
            //            std::unique_lock<std::mutex> lock(objectsListLock, std::try_to_lock);

            //            // If the main thread is busy or suspended, skip processing this frame safely
            //            if (!lock.owns_lock()) {
            //                std::this_thread::sleep_for(std::chrono::milliseconds(16));
            //                continue;
            //            }                        
            //            //bool for is player was found
            //            bool playerFound = false;
            //            //for each existing player in current players, look for matching id
            //            for (Object* existingPlayer : objects) {
            //                //if found, set boolean to true, set values, and break from for loop
            //                if (existingPlayer->objectId == retrievedId) {
            //                    //if not this player, update positions
            //                    if (existingPlayer->objectId != player->objectId) {
            //                        existingPlayer->posX = retrievedX;
            //                        existingPlayer->posY = retrievedY;
            //                    }
            //                    playerFound = true;
            //                    break;
            //                }
            //            }

            //            //if this player was not found
            //            if (!playerFound) {
            //                //if this player is new, immediately set to retrieved id as server pushes new player id to front of response
            //                if (player->objectId == -1) {
            //                    player->objectId = retrievedId;
            //                }
            //                //if not new creation locally or id already assigned, dont touch this player and create new player for object list
            //                else if (retrievedId != player->objectId) {
            //                    // Only create object if it's a genuine remote player

            //                    //added retrieved Id to object creation, should be fine. Also changed params to set components
            //                    Object* newPlayer = createObjects(playerName, playerWidth, playerHeight,
            //                        retrievedX, retrievedY, playerIsMovable);

            //                    setComponent(newPlayer, "speed", playerSpeed);
            //                    setComponent(newPlayer, "jumpSpeed", playerJumpspeed);
            //                    setComponent(newPlayer, "gravity", playerGravity);
            //                    setComponent(newPlayer, "sprite", playerSprite);

            //                     //playerSpeed,
            //                     //   playerJumpspeed, playerGravity,
            //                     //   playerSprite, playerIsMoveable)
            //                    newPlayer->objectId = retrievedId;
            //                }
            //            }
            //        }
            //        
            //    }
//                    
//        }
//        //prevention for thread throttling
//        std::this_thread::sleep_for(std::chrono::milliseconds(16));
//    }
//    // Close the socket and context after use
//    requester.close();
//    context.close();
//}
//
#include"Client.h"

//mutex for objects list
std::mutex objectsListLock;
void request_client(Object* player) {
    // Create the context with appropriate number of threads
    zmq::context_t context(THREADS);

    // Connect to main server port 5555 for handshake
    zmq::socket_t client_socket(context, zmq::socket_type::req);
    client_socket.connect("tcp://localhost:5555");

    //send connect message to have server connect to unique endpoint
    std::string connect_msg = "CONNECT";
    zmq::message_t handshake_req(connect_msg.size());
    std::memcpy(handshake_req.data(), connect_msg.data(), connect_msg.size());
    client_socket.send(handshake_req, zmq::send_flags::none);

    zmq::message_t handshake_rep;
    //recieve inproc endpoint to use for connection
    client_socket.recv(handshake_rep, zmq::recv_flags::none);
    std::string dedicatedEndpoint(static_cast<char*>(handshake_rep.data()), handshake_rep.size());

    // Disconnect from 5555 and connect directly to dedicated thread endpoint
    client_socket.disconnect("tcp://localhost:5555");
    client_socket.connect(dedicatedEndpoint);

    // while server is running
    while (isRunning.load()) {

        float xCoord = player->posX;
        float yCoord = player->posY;
        //unique player object id. needs to be initialized to negative one so it does not match a server id, then when returned that object id from server is official one
        int id = player->objectId;
        
        //convert field to string for server message
        std::string payload = std::format("{},{},{};", id, xCoord, yCoord);
        
        zmq::message_t req(payload.size());
        std::memcpy(req.data(), payload.data(), payload.size());
        client_socket.send(req, zmq::send_flags::none);

        zmq::message_t rep;
        auto res = client_socket.recv(rep, zmq::recv_flags::none);

        //if result from server is not empty
        if (res) {
            std::string reply_str(static_cast<char*>(rep.data()), rep.size());
            //create string stream for delimeiter to separate player entities
            std::stringstream ss(reply_str);
            //current entity
            std::string entity_str;

            while (std::getline(ss, entity_str, ';')) {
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

                    {
                        //take mutex lock for handling objects list to prevent race conditions with threads
                        std::unique_lock<std::mutex> lock(objectsListLock, std::try_to_lock);

                        // If the main thread is busy or suspended, skip processing this frame safely
                        if (!lock.owns_lock()) {
                            std::this_thread::sleep_for(std::chrono::milliseconds(16));
                            continue;
                        }
                        //bool for is player was found
                        bool playerFound = false;
                        //for each existing player in current players, look for matching id
                        for (Object* existingPlayer : objects) {
                            //if found, set boolean to true, set values, and break from for loop
                            if (existingPlayer->objectId == retrievedId) {
                                //if not this player, update positions
                                if (existingPlayer->objectId != player->objectId) {
                                    existingPlayer->posX = retrievedX;
                                    existingPlayer->posY = retrievedY;
                                }
                                playerFound = true;
                                break;
                            }
                        }

                        //if this player was not found
                        if (!playerFound) {
                            //if this player is new, immediately set to retrieved id as server pushes new player id to front of response
                            if (player->objectId == -1) {
                                player->objectId = retrievedId;
                            }
                            //if not new creation locally or id already assigned, dont touch this player and create new player for object list
                            else if (retrievedId != player->objectId) {
                                // Only create object if it's a genuine remote player

                                //added retrieved Id to object creation, should be fine. Also changed params to set components
                                Object* newPlayer = createObjects(playerName, playerWidth, playerHeight,
                                    retrievedX, retrievedY, playerIsMovable);

                                setComponent(newPlayer, "speed", playerSpeed);
                                setComponent(newPlayer, "jumpSpeed", playerJumpspeed);
                                setComponent(newPlayer, "gravity", playerGravity);
                                setComponent(newPlayer, "sprite", playerSprite);

                                //playerSpeed,
                                //   playerJumpspeed, playerGravity,
                                //   playerSprite, playerIsMoveable)
                                newPlayer->objectId = retrievedId;
                            }
                        }
                    }

                }
            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }

    client_socket.close();
    context.close();
}
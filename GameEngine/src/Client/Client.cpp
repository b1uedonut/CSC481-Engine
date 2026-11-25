#include "Client.h"

//mutex lock handling objects list
std::mutex objectsListLock;
Event* currentEvent = nullptr;

//networked event handler (we chose death event) that sets currentEvent pointer to the passed event
void onPlayerDeath(Event* event) {
    currentEvent = event;
}

void request_client(Object* object, float* offset) {
    //lists to track knownObjects and retrieved ids to handle disconnected players 
    std::list<int> knownObjectIds;
    std::list<int> retrievedIds;


    //create context and connect to main server socket
    zmq::context_t context(THREADS);
    zmq::socket_t client_socket(context, zmq::socket_type::req);
    client_socket.connect("tcp://localhost:5555");

    //send CONNECT message to get unique endpoint for server communication
    std::string connect_msg = "CONNECT";
    zmq::message_t handshake_req(connect_msg.size());
    std::memcpy(handshake_req.data(), connect_msg.data(), connect_msg.size());
    client_socket.send(handshake_req, zmq::send_flags::none);

    //recieve unique endpoint for connection to server
    zmq::message_t handshake_rep;
    auto handshake_result = client_socket.recv(handshake_rep, zmq::recv_flags::none);
    if (!handshake_result) {
        return;
    }

    //convert endpoint message from server to string and parse
    std::string handshake_str(static_cast<char*>(handshake_rep.data()), handshake_rep.size());
    std::stringstream handshake_ss(handshake_str);
    std::string dedicatedEndpoint, assignedIdStr;

    std::getline(handshake_ss, dedicatedEndpoint, ',');
    std::getline(handshake_ss, assignedIdStr);

    object->objectId = std::stoi(assignedIdStr);

    //disconnect from main server socket and connect to given dedicated one
    client_socket.disconnect("tcp://localhost:5555");
    client_socket.set(zmq::sockopt::rcvtimeo, 500);
    client_socket.connect(dedicatedEndpoint);

    //set local variable as given object id
    int localObjectId = object->objectId;



    while (isRunning.load()) {

        float xCoord = object->posX + *offset;
        float yCoord = object->posY;

        //send object id, x and y positions, and player type as message to server
        std::string toServer;

        toServer = std::format("{},{},{},{}", localObjectId, xCoord, yCoord, PLAYER);
        
        //check if there is a pointer to a networked event, if so append event info to server message
        if (currentEvent != nullptr) {
            //append event name
            toServer.append(",");
            toServer.append(currentEvent->name);

            //append event component map count 
            int componentCount = static_cast<int>(currentEvent->eventComponents.size());
            toServer.append(","); 
            toServer.append(std::to_string(componentCount));

            //append each component's key (name) and value
            for (const auto& [key, value] : currentEvent->eventComponents) {
                toServer.append(",");
                toServer.append(key);
                toServer.append(","); 
                // Use std::visit to safely extract types out of std::variant
                std::visit([&toServer](auto&& arg) {
                    using T = std::decay_t<decltype(arg)>;

                    if constexpr (std::is_same_v<T, SDL_Scancode>) {
                        // Cast enums to int for numeric serialization
                        toServer.append(std::to_string(static_cast<int>(arg)));
                    }
                    else if constexpr (std::is_same_v<T, std::string>) {
                        toServer.append(arg);
                    }
                    else if constexpr (std::is_same_v <T, std::list<SDL_Scancode>>) {
                        toServer.append(std::to_string(arg.size()));
                    }
                    else if constexpr (std::is_same_v<T, Object*>) {
                        toServer.append(arg->name);
                    }
                    else {
                        // For float, int, double, bool, etc.
                        toServer.append(std::to_string(arg));
                    }
                }, value);
            }
        }

        //end message with semi-colon regardless of event or not
        toServer.append(";");

        zmq::message_t request(toServer.size());
        std::memcpy(request.data(), toServer.data(), toServer.size());

        client_socket.send(request, zmq::send_flags::none);

        //recieve server reply
        zmq::message_t reply;
        auto result = client_socket.recv(reply, zmq::recv_flags::none);

        if (!result) {
            //if no reply close socket and reconnect
            client_socket.close();
            client_socket = zmq::socket_t(context, zmq::socket_type::req);
            client_socket.set(zmq::sockopt::rcvtimeo, 500);
            client_socket.connect(dedicatedEndpoint);
            std::this_thread::sleep_for(std::chrono::milliseconds(16));
            continue;
        }
        //convert server message into stringstream for parsing
        std::string reply_str(static_cast<char*>(reply.data()), reply.size());
        std::stringstream ss(reply_str);
        std::string entity_str;

        //clear retrieved ids list and initialize parsedFrameEntities
        retrievedIds.clear();
        std::vector<std::tuple<int, float, float, int>> parsedFrameEntities;

        //while there are more objects within the stringstream, parse their values and push to parsedFrameEntities vector
        while (std::getline(ss, entity_str, ';')) {
            if (entity_str.empty()) continue;

            std::stringstream entity_ss(entity_str);
            std::string idToken, xToken, yToken, typeToken;

            if (std::getline(entity_ss, idToken, ',') &&
                std::getline(entity_ss, xToken, ',') &&
                std::getline(entity_ss, yToken, ',') &&
                std::getline(entity_ss, typeToken)) {

                int retrievedId = std::stoi(idToken);
                float retrievedX = std::stof(xToken);
                float retrievedY = std::stof(yToken);
                int retrievedType = std::stoi(typeToken);

                retrievedIds.push_back(retrievedId);
                parsedFrameEntities.push_back({ retrievedId, retrievedX, retrievedY, retrievedType});
            }
        }

        {
            //lock objects list mutex, and for each parsedFrameEntity (object values), update or create a client side object for it
            std::unique_lock<std::mutex> lock(objectsListLock);

            for (const auto& [retrievedId, retrievedX, retrievedY, retrievedType] : parsedFrameEntities) {

                //search for a matching object id in objects list and update position and collisionBox for object if found
                bool playerFound = false;
                for (Object* existingPlayer : objects) {
                    if (existingPlayer->objectId == retrievedId) {
                        existingPlayer->posX = retrievedX - *offset; //We subtract an offset (For side scrolling)
                        existingPlayer->posY = retrievedY;
                        if (hasComponent(existingPlayer, "targetPosX")) {
                            setComponent(existingPlayer, "targetPosX", retrievedX - *offset);
                        }
                        if (hasComponent(existingPlayer, "targetPosY")) {
                            setComponent(existingPlayer, "targetPosY", retrievedY);
                        }
                        playerFound = true;
                        updateServerObject(existingPlayer);
                        break;
                    }
                }

                //if not found, create a new player or platform based on retrievedType for client
                if (!playerFound) {
                    //if player type, create a new player using the pointer to the selected player as a template
                    if (retrievedType == PLAYER) {
                        Object* mainPlayer = getPlayer();
                        if (mainPlayer == nullptr) {
                            break;
                        }
                        const char* playerName = mainPlayer->name;
                        int playerWidth = mainPlayer->width;
                        int playerHeight = mainPlayer->height;

                        Object * newPlayer = createObjects(playerName, playerWidth, playerHeight,
                            retrievedX - *offset, retrievedY, true, true);
                        if (hasComponent(mainPlayer, "sprite")) {
                            Sprite* playerSprite = mainPlayer->getComponent<Sprite*>("sprite");
                            setComponent(newPlayer, "sprite", playerSprite);
                        }

                        newPlayer->objectId = retrievedId;
                        knownObjectIds.push_back(retrievedId);
                    }
                    else {
                        //if platform type, create a new platform using the pointer to the selected platform as a template and the platformSprite
                        Object* mainPlatform = getPlatform();

                        if (mainPlatform == nullptr) {
                            break;
                        }
                        const char* platformName = mainPlatform->name;
                        int platformWidth = mainPlatform->width;
                        int platformHeight = mainPlatform->height;
                        Object* newPlatform = createObjects(platformName, platformWidth, platformHeight,
                            retrievedX - *offset, retrievedY, true, true);
                        Sprite* sprite = getPlatformSprite();
                        setComponent(newPlatform, "sprite", sprite);
                        setComponent(newPlatform, "collisionBox", new SDL_FRect(retrievedX, retrievedY, platformWidth, platformHeight));

                        newPlatform->objectId = retrievedId;
                        knownObjectIds.push_back(retrievedId);
                    }
                   
                }
                else {
                    //for knownObjects that match retrievedId, and if not found, add to knownObjectsIds list
                    bool alreadyTracked = (std::find(knownObjectIds.begin(), knownObjectIds.end(), retrievedId) != knownObjectIds.end());
                    if (!alreadyTracked) {
                        knownObjectIds.push_back(retrievedId);
                    }
                }
            }
            //initialize retrievedSet as retrievedIds and an iDsToRemove list to ensure clients no longer connected to server are removed from the client side
            std::unordered_set<int> retrievedSet(retrievedIds.begin(), retrievedIds.end());
            std::vector<int> idsToRemove;

            //for knownIds check if a match is found in the retrievedSet and is not the localObjectId, if not, put in idsToRemove list
            for (int kId : knownObjectIds) {
                if (retrievedSet.find(kId) == retrievedSet.end() && kId != localObjectId) {
                    idsToRemove.push_back(kId);
                }
            }
            //for idsToRemove, remove iit from the knownObjectIds and handle removal from objects list
            for (int missingId : idsToRemove) {

                knownObjectIds.remove(missingId);

                objects.remove_if([missingId](Object* obj) {
                    if (obj->objectId == missingId) {
                        return true;
                    }
                    return false;
                    });
            }
            //reset currentEvent pointer to null
            currentEvent = nullptr;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }
    //close socket and context on client close
    client_socket.close();
    context.close();
}


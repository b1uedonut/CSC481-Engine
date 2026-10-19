#include "Client.h"

std::mutex objectsListLock;

void request_client(Object* player) {
    std::list<int> knownObjectIds;
    std::list<int> retrievedIds;

    zmq::context_t context(THREADS);
    zmq::socket_t client_socket(context, zmq::socket_type::req);
    client_socket.connect("tcp://localhost:5555");

    std::string connect_msg = "CONNECT";
    zmq::message_t handshake_req(connect_msg.size());
    std::memcpy(handshake_req.data(), connect_msg.data(), connect_msg.size());
    client_socket.send(handshake_req, zmq::send_flags::none);

    zmq::message_t handshake_rep;
    auto handshake_result = client_socket.recv(handshake_rep, zmq::recv_flags::none);
    if (!handshake_result) {
        return;
    }

    std::string handshake_str(static_cast<char*>(handshake_rep.data()), handshake_rep.size());
    std::stringstream handshake_ss(handshake_str);
    std::string dedicatedEndpoint, assignedIdStr;

    std::getline(handshake_ss, dedicatedEndpoint, ',');
    std::getline(handshake_ss, assignedIdStr);

    player->objectId = std::stoi(assignedIdStr);

    client_socket.disconnect("tcp://localhost:5555");
    client_socket.set(zmq::sockopt::rcvtimeo, 500);
    client_socket.connect(dedicatedEndpoint);

    int localPlayerId = player->objectId;

    while (isRunning.load()) {
        float xCoord = player->posX;
        float yCoord = player->posY;

        std::string toServer = std::format("{},{},{};", localPlayerId, xCoord, yCoord);
        zmq::message_t request(toServer.size());
        std::memcpy(request.data(), toServer.data(), toServer.size());

        client_socket.send(request, zmq::send_flags::none);

        zmq::message_t reply;
        auto result = client_socket.recv(reply, zmq::recv_flags::none);

        if (!result) {
            client_socket.close();
            client_socket = zmq::socket_t(context, zmq::socket_type::req);
            client_socket.set(zmq::sockopt::rcvtimeo, 500);
            client_socket.connect(dedicatedEndpoint);
            std::this_thread::sleep_for(std::chrono::milliseconds(16));
            continue;
        }

        std::string reply_str(static_cast<char*>(reply.data()), reply.size());
        std::stringstream ss(reply_str);
        std::string entity_str;

        retrievedIds.clear();
        std::vector<std::tuple<int, float, float>> parsedFrameEntities;

        while (std::getline(ss, entity_str, ';')) {
            if (entity_str.empty()) continue;

            std::stringstream entity_ss(entity_str);
            std::string idToken, xToken, yToken;

            if (std::getline(entity_ss, idToken, ',') &&
                std::getline(entity_ss, xToken, ',') &&
                std::getline(entity_ss, yToken)) {

                int retrievedId = std::stoi(idToken);
                float retrievedX = std::stof(xToken);
                float retrievedY = std::stof(yToken);

                retrievedIds.push_back(retrievedId);
                parsedFrameEntities.push_back({ retrievedId, retrievedX, retrievedY });
            }
        }

        {
            std::unique_lock<std::mutex> lock(objectsListLock);

            for (const auto& [retrievedId, retrievedX, retrievedY] : parsedFrameEntities) {
                if (retrievedId == localPlayerId) {
                    continue;
                }

                bool playerFound = false;
                for (Object* existingPlayer : objects) {
                    if (existingPlayer->objectId == retrievedId) {
                        existingPlayer->posX = retrievedX;
                        existingPlayer->posY = retrievedY;
                        playerFound = true;
                        break;
                    }
                }

                if (!playerFound) {
                    Object* newPlayer = createObjects(playerName, playerWidth, playerHeight,
                        retrievedX, retrievedY, playerIsMovable);
                    //setComponent(newPlayer, "speed", playerSpeed);
                    //setComponent(newPlayer, "jumpSpeed", playerJumpspeed);
                    //setComponent(newPlayer, "gravity", playerGravity);
                    setComponent(newPlayer, "sprite", playerSprite);

                    newPlayer->objectId = retrievedId;
                    knownObjectIds.push_back(retrievedId);
                }
                else {
                    bool alreadyTracked = (std::find(knownObjectIds.begin(), knownObjectIds.end(), retrievedId) != knownObjectIds.end());
                    if (!alreadyTracked) {
                        knownObjectIds.push_back(retrievedId);
                    }
                }
            }

            std::unordered_set<int> retrievedSet(retrievedIds.begin(), retrievedIds.end());
            std::vector<int> idsToRemove;

            for (int kId : knownObjectIds) {
                if (retrievedSet.find(kId) == retrievedSet.end() && kId != localPlayerId) {
                    idsToRemove.push_back(kId);
                }
            }

            for (int missingId : idsToRemove) {

                knownObjectIds.remove(missingId);

                objects.remove_if([missingId](Object* obj) {
                    if (obj->objectId == missingId) {
                        return true;
                    }
                    return false;
                    });
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }

    client_socket.close();
    context.close();
}

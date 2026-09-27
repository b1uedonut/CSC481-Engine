#include"Client.h"
#include <zmq.hpp>
#include <iostream>
#include <thread>
#include <string>
#include <chrono>

std::vector<Object*> currentPlayers;

std::string request_client(Object player) {
    // Create the context with appropriate number of threads
    zmq::context_t context(THREADS);
    // create a req-rep socket for communication
    zmq::socket_t requester(context, zmq::socket_type::req);
    requester.connect("tcp://localhost:5555");
    // bind the socket to a local host port(same as server's)
    while (true) {
        // String to send as request to the server
        float xCoord = player.posX;
        float yCoord = player.posY;
        //unique player object id. needs to be initialized to negative one so it does not match a seerver id, then when returned that object id from server is official one
        int id = player.objectId;

        std::string toServer = std::format("{},{},{};", id, xCoord, yCoord);
       
        zmq::message_t request(toServer.size());
        memcpy(request.data(), toServer.data(), toServer.size());
        requester.send(request, zmq::send_flags::none);

        // Create a zmq message with the above string 
        zmq::message_t reply;
        // Recieve message from the socket and print to console
        auto result = requester.recv(reply, zmq::recv_flags::none);
        if (result) {
            std::string reply_str(static_cast<char*>(reply.data()), reply.size());

            //track currentIdx of string
            int currentIdx = 0;

            int msgLength = static_cast<int>(reply_str.length());
            int idIdx = 0;
            int xIdx = 0;
            int yIdx = 0;

            //read player objects while currentIdx is less than string length
            while (currentIdx < msgLength) {
                //set initial index to use for substring of id
                int initialIdx = currentIdx;
                bool playerFound = false;
                //pointer to playerObject if found
                Object* player = nullptr;

                //set currenChar to currentIdx of string
                char currentChar = reply_str[currentIdx];
                //while currrent char does not equal ,
                while (currentChar != ',') {
                    //increment the idIdx and currentChar
                    idIdx++;
                    currentIdx++;
                    currentChar = reply_str[currentIdx];
                }

                //increment past the comma
                currentIdx++;
                currentChar = reply_str[currentIdx];

                //get substring of id and convert to int
                std::string sub = reply_str.substr(initialIdx, idIdx);
                int retrievedId = std::stoi(sub);

                //search for player and pass pointer to object if found
                for (int i = 0; i < currentPlayers.size(); i++) {
                    if (currentPlayers[i]->objectId == retrievedId) {
                        playerFound = true;
                        player = currentPlayers[i];
                    }
                }

                //while currrent char does not equal ,
                while (currentChar != ',') {
                    xIdx++;
                    currentIdx++;
                    currentChar = reply_str[currentIdx];
                }

                //get substring of xPos and convert to float, (idIdx + 1) to account for comma when calculating sixe of xPos
                std::string subX = reply_str.substr(idIdx, xIdx - (idIdx + 1));
                float retrievedX = std::stof(subX);

                //if player was found change xPos
                if (playerFound) {
                    player->posX = retrievedX;
                }

                //increment past comma
                currentIdx++;
                currentChar = reply_str[currentIdx];

                //while currentChar doesn't equal ;, char for end of objects
                while (currentChar != ';') {
                    yIdx++;
                    currentIdx++;
                    currentChar = reply_str[currentIdx];
                }

                //same as xPos substring
                std::string subY = reply_str.substr(xIdx, yIdx - (xIdx + 1));
                float retrievedY = std::stof(subY);

                if (playerFound) {
                    player->posY = retrievedY;
                }

                //if the player was never found, create a new player client for current players list and push to the back
                if (!playerFound) {
                    Object* newPlayer = getPlayer();
                    newPlayer->objectId = retrievedId;
                    newPlayer->posX = retrievedX;
                    newPlayer->posY = retrievedY;
                    currentPlayers.push_back(newPlayer);
                }

                //increment currentIdx to get past semi colon, but check that it is not the end of the message to prevent seg fault
                currentIdx++;
                if (currentIdx != msgLength) {
                    currentChar = reply_str[currentIdx];

                }

            }
        }
        
    }
    // Close the socket and context after use
    requester.close();
    context.close();
}


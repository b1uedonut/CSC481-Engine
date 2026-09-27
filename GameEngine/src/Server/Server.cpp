#include "Server.h"
#include <zmq.hpp>
#include <iostream>
#include <thread>
#include <string>
#include <chrono>
#include<cstddef>

// variable for parameter to be used in context creation call
#define THREADS 1

int nextId = 1;
std::vector<Player> currentPositions;

void reply_handler() {
    // Create the context with appropriate number of threads
    zmq::context_t context(THREADS);
    // Create a req-rep socket for communication
    zmq::socket_t responder(context, zmq::socket_type::rep);
    responder.bind("tcp://:5555");
    // Bind the socket to a local host port(same as client's)
    while (true) {
        // Recieve the message from the client in the socket
        zmq::message_t request;
        responder.recv(request, zmq::recv_flags::none);
        // Retrieve the message and convert to string and print to console 
        std::string request_str(static_cast<char*>(request.data()), request.size());

        //bool logic for each section of object (id, x, y)
        bool endSection = false;
        int idIdx = 0;

        //while we have not reached end of current section of object 
        while (!endSection) {
            //if idIdx does not equal comma increment, else end section
            if (request_str[idIdx] != ',') {
                idIdx++;
            }
            else {
                endSection = true;
            }
        }

        //get substring of id (no intialIdx like client bc no need for multiple object searches)
        std::string sub = request_str.substr(0, idIdx);
        int retrievedId = std::stoi(sub);

        bool playerExists = false;
        //pointer to player obj
        Player* player = nullptr;

        //search for player and if found, point to the player 
        for (int i = 0; i < currentPositions.size(); i++) {
            if (currentPositions[i].objectId == retrievedId) {
                playerExists = true;
                player = &currentPositions[i];
            }
        }

        //reset bool for next section
        endSection = false;
        //plus one to skip comma
        int xIdx = idIdx + 1;

        while (!endSection) {
            if (request_str[xIdx] != ',') {
                xIdx++;
            }
            else {
                endSection = true;
            }
        }

        //get substring for x and convert to float (idIdx + 1 for start of substring after comma)
        std::string subX = request_str.substr(idIdx + 1, xIdx - (idIdx + 1));
        float retrievedX = std::stof(subX);

        //if player exists, change x position to one from client
        if (playerExists) {
            player->posX = retrievedX;
        }
       
        //reset bool
        endSection = false;
        //plus one to skip comma
        int yIdx = xIdx + 1;

        while (!endSection) {
            if (request_str[yIdx] != ';') {
                yIdx++;
            }
            else {
                endSection = true;
            }
        }

        //same as xPos 
        std::string subY = request_str.substr(xIdx + 1, yIdx - (xIdx + 1));
        float retrievedY = std::stof(subY);

        if (playerExists) {
            player->posY = retrievedY;

        }
        
        //if the Player does not exist, create a new player with sent values EXCEPT object id, use the next available objectID from header and increment, then push to list
        if (!playerExists) {
            Player newPlayer = { nextId, retrievedX, retrievedY };
            nextId++;
            currentPositions.push_back(newPlayer);
        }
        //initialize reply string
        std::string reply_str = "";
        //for each player in list convert fields to string and append to reply
        for (int i = 0; i < currentPositions.size(); i++) {
            reply_str.append(std::to_string(currentPositions[i].objectId)).append(",");
            reply_str.append(std::to_string(currentPositions[i].posX)).append(",");
            reply_str.append(std::to_string(currentPositions[i].posY)).append(";");
        }

        // Construct a ZMQ message from a string and reply on the socket 
        zmq::message_t reply(reply_str.size());
        memcpy(reply.data(), reply_str.data(), reply_str.size());
        responder.send(reply, zmq::send_flags::none);
    }
    // Close the socket and context after use
    responder.close();
    context.close();
}

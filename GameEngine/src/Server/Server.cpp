#include"Server.h"
#include <zmq.hpp>
#include <iostream>
#include <thread>
#include <string>
#include <chrono>

// variable for parameter to be used in context creation call
#define THREADS 1

void reply_handler() {
    // Create the context with appropriate number of threads
    zmq::context_t context(THREADS);
    // Create a req-rep socket for communication
    zmq::socket_t responder(context, zmq::socket_type::rep);
    responder.bind("tcp://:5555");
    // Bind the socket to a local host port(same as client's)
    std::cout << "Waiting for Client to send a message" << std::endl;
    while (true) {
        // Recieve the message from the client in the socket
        zmq::message_t request;
        responder.recv(request, zmq::recv_flags::none);
        // Retrieve the message and convert to string and print to console 
        std::string request_str(static_cast<char*>(request.data()), request.size());
        std::cout << "Received request from client: " << request_str << std::endl;
        // Construct a ZMQ message from a string and reply on the socket 
        std::string reply_str = "Hello Client";
        zmq::message_t reply(reply_str.size());
        memcpy(reply.data(), reply_str.data(), reply_str.size());
        responder.send(reply, zmq::send_flags::none);
    }
    // Close the socket and context after use
    responder.close();
    context.close();
}

int mainServer() {
    reply_handler();
    return 0;
}
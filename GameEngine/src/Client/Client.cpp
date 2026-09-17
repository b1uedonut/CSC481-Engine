#include"Client.h"
#include <zmq.hpp>
#include <iostream>
#include <thread>
#include <string>
#include <chrono>

void request_client() {
    // Create the context with appropriate number of threads
    zmq::context_t context(THREADS);
    // create a req-rep socket for communication
    zmq::socket_t requester(context, zmq::socket_type::req);
    // bind the socket to a local host port(same as server's)
    requester.connect("tcp://localhost:5555");
    std::cout << "\nWaiting to send a request to the server" << std::endl;
    while (true) {
        // String to send as request to the server
        std::string req_string;

        std::cout << "\n>Enter message to send: ";
        std::cin.ignore();
        std::getline(std::cin, req_string);

        zmq::message_t request(req_string.size());
        memcpy(request.data(), req_string.data(), req_string.size());
        requester.send(request, zmq::send_flags::none);

        // Create a zmq message with the above string 
        zmq::message_t reply;
        // Recieve message from the socket and print to console
        //requester.recv(reply, zmq::recv_flags::none);
        std::string reply_str(static_cast<char*>(reply.data()), reply.size());
        std::cout << "Received reply from server: " << reply_str << std::endl;
    }
    // Close the socket and context after use
    requester.close();
    context.close();
}

int mainClient() {
    request_client();

    return 0;
}
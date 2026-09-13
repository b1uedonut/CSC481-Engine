#include <zmq.hpp>

// variable for parameter to be used in context creation call
# define THREADS 1

/*
* request_client is called on when the user chooses the Request-Reply style communication for the client, in which
* the client sends a request to the server and the server responds with a message of its own
*/
void request_client();

/*
* subscribe_client is called on when the user chooses the Publish-Subscribe style communication for the client, in which
* the client listens for and recieves updates from the server 
*/
void subscribe_client();

/*
* Called on start for the client class in which the client is prompted to enter the corresponding number for the client
* behavior. Once a choice is given, that server/client relationship is called and runs in a loop while the server lives
*/
int mainClient();
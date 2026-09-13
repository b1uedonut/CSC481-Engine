#include <zmq.hpp>

// variable for parameter to be used in context creation call
#define THREADS 1

/*
* (Utilizes M4 code starter on moodle)
* reply_handler is called on when the user chooses the Request-Reply style communication for the server, in which
* the server listens for a client call, and when it occurs, the server responds, then closing the context upon finish
*/
void reply_handler();

/*
* (Utilizes M4 code starter on moodle)
* pub_handler is called on when the user chooses the Publish-Subscribe style communication for the server, in which
* the server publishes updates and all connected clients receive those updates
*/
void pub_handler();

/*
* (Utilizes M4 code starter on moodle)
* Called on start for the server class in which the client is prompted to enter the corresponding number for the server
* behavior. Once a choice is given, that server/client relationship is called and runs in a loop while the server lives
*/
int mainServer();
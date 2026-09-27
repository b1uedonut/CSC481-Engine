#include <zmq.hpp>
#include "../Object/Object.h"
#include "../Object/ObjectHandler.h"
// variable for parameter to be used in context creation call
# define THREADS 1

typedef struct {
	int objectId;
	float posX;
	float posY;
} PlayerClient;

std::vector<PlayerClient> currentPlayers;

/*
* (Utilizes M4 code starter on moodle)
* request_client is called on when the user chooses the Request-Reply style communication for the client, in which
* the client sends a request to the server and the server responds with a message of its own.
*/
std::string request_client(Object player);


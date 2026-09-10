#include"Server.h"


int serverLoop() {
	zmq::context_t  context(1);

	zmq::socket_t socket(context, zmq::socket_type::rep);
	socket.bind("tcp://localhost:5555");

	return 0;
}

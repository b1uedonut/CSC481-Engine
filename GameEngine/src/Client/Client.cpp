#include"Client.h"


int clientLoop() {
	zmq::context_t  context(1);

	zmq::socket_t  socket(context, zmq::socket_type::req);
	socket.connect("tcp://localhost:5555");

	return 0;
}

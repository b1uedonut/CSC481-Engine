#include "Server.h"

#define THREADS 1

int nextId = 0;
std::list<Player*> currentPositions;
std::atomic<bool> isRunning{ true };
std::mutex serverPositionsMutex;
std::atomic<int> clientCounter{ 0 };

void dedicatedClientWorker(std::string tcpEndpoint, int assignedPlayerId) {
    zmq::context_t worker_context(1);
    zmq::socket_t worker_socket(worker_context, zmq::socket_type::rep);

    worker_socket.bind(tcpEndpoint);
    worker_socket.set(zmq::sockopt::rcvtimeo, 100);

    int timeoutCount = 0;
    const int MAX_TIMEOUTS = 5;

    {
        std::lock_guard<std::mutex> lock(serverPositionsMutex);
        Player* preRegisteredPlayer = new Player();
        preRegisteredPlayer->objectId = assignedPlayerId;
        preRegisteredPlayer->posX = 0.0f;
        preRegisteredPlayer->posY = 0.0f;
        currentPositions.push_front(preRegisteredPlayer);
    }

    while (isRunning.load()) {
        zmq::message_t request;
        auto result = worker_socket.recv(request, zmq::recv_flags::none);

        if (!result) {
            timeoutCount++;
            if (timeoutCount >= MAX_TIMEOUTS) {
                break;
            }
            continue;
        }

        timeoutCount = 0; 

        std::string request_str(static_cast<char*>(request.data()), request.size());
        if (!request_str.empty() && request_str.back() == ';') {
            request_str.pop_back();
        }

        std::stringstream ss(request_str);
        std::string idToken, xToken, yToken;

        if (std::getline(ss, idToken, ',') &&
            std::getline(ss, xToken, ',') &&
            std::getline(ss, yToken)) {

            float retrievedX = std::stof(xToken);
            float retrievedY = std::stof(yToken);

            {
                std::lock_guard<std::mutex> lock(serverPositionsMutex);
                for (Player* existingPlayer : currentPositions) {
                    if (existingPlayer->objectId == assignedPlayerId) {
                        existingPlayer->posX = retrievedX;
                        existingPlayer->posY = retrievedY;
                        break;
                    }
                }
            }
        }

        std::string reply_str = "";
        {
            std::lock_guard<std::mutex> lock(serverPositionsMutex);
            for (const auto& pos : currentPositions) {
                reply_str += std::to_string(pos->objectId) + "," +
                    std::to_string(pos->posX) + "," +
                    std::to_string(pos->posY) + ";";
            }
        }

        zmq::message_t reply(reply_str.size());
        std::memcpy(reply.data(), reply_str.data(), reply_str.size());
        worker_socket.send(reply, zmq::send_flags::none);
    }

    {
        std::lock_guard<std::mutex> lock(serverPositionsMutex);
        currentPositions.remove_if([assignedPlayerId](Player* p) {
            if (p->objectId == assignedPlayerId) {
                delete p;
                return true;
            }
            return false;
            });
    }

    worker_socket.close();
    worker_context.close();
}

void reply_handler() {
    zmq::context_t context(1);
    zmq::socket_t main_listener(context, zmq::socket_type::rep);
    main_listener.bind("tcp://*:5555");
    main_listener.set(zmq::sockopt::rcvtimeo, 100);

    int basePort = 5556;

    while (isRunning.load()) {
        zmq::message_t request;
        auto result = main_listener.recv(request, zmq::recv_flags::none);

        if (result) {
            std::string msg(static_cast<char*>(request.data()), request.size());
            if (msg == "CONNECT") {
                int assignedId = nextId++;
                int assignedPort = basePort + assignedId;

                std::string serverEndpoint = "tcp://*:" + std::to_string(assignedPort);
                std::string clientEndpoint = "tcp://localhost:" + std::to_string(assignedPort) + "," + std::to_string(assignedId);

                runDedicatedClientThread(serverEndpoint, assignedId);

                zmq::message_t reply(clientEndpoint.size());
                std::memcpy(reply.data(), clientEndpoint.data(), clientEndpoint.size());
                main_listener.send(reply, zmq::send_flags::none);
            }
        }
    }

    main_listener.close();
    context.close();
}

void runDedicatedClientThread(std::string tcpEndpoint, int clientId) {
    std::thread asyncThread([tcpEndpoint, clientId]() {
        dedicatedClientWorker(tcpEndpoint, clientId);
        });
    asyncThread.detach();
}

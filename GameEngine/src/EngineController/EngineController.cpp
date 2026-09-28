#include "EngineController.h"

void start() {
	running = true;
	startThreads();
}

void update() {

}

void end() {
	running = false;
	endThreads();
	destroyObjects();
}
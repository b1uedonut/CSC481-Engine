#include "EngineController.h"

void start(Sprite* playerSprite) {
	running = true;
	startThreads();

	setPlayer("sprite", 64, 64, 100, 300, 250, 500, 0, playerSprite, true);
}

void update() {

}

void end() {
	running = false;
	endThreads();
	destroyObjects();
}
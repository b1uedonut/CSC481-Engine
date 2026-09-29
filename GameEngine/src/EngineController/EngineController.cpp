#include "EngineController.h"

void start(Sprite* playerSprite) {
	gameRunning = true;
	startThreads();

	setPlayer("sprite", 64, 64, 100, 300, 250, 500, 0, playerSprite, true);
}

void update() {

}

void end() {
	gameRunning = false;
	endThreads();
	destroyObjects();
}
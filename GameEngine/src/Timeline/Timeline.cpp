#include "Timeline.h"


void Timeline::init() {
	prevTime = SDL_GetTicks();
}

double Timeline::getDelta() {
	return delta * speed;
}

void Timeline::update() {
	if (!paused) {
		elapsedPausedTime += (SDL_GetTicks() - lastPausedTime) / tic;
	}

	currentTime = SDL_GetTicks();
	delta = (currentTime - prevTime) / tic;
	prevTime = currentTime;
	timeElapsed += delta * speed;
}

void Timeline::setSpeed(float newSpeed) {
	if (!paused) {
		speed = newSpeed;
	}
}

void Timeline::togglePause() {
	if (!paused) {
		elapsedPausedTime = 0;
		lastPausedTime = SDL_GetTicks();
		speed = 0;
		paused = true;
	}
	else {
		speed = 1.0;
		paused = false;
	}
}

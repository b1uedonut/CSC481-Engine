#include "Timeline.h"

Timeline* timeLineInstance = nullptr;

// Initializes the time as the current tick count in SDL
void Timeline::init() {
	prevTime = SDL_GetTicks();
}

// Returns time delta scaled by the game speed
double Timeline::getDelta() {
	return delta * speed;
}

// Updates current time and time delta, if game is paused updates elapsed paused time as well
void Timeline::update() {
	if (paused) {
		elapsedPausedTime += (SDL_GetTicks() - lastPausedTime) / tic;
	}

	currentTime = SDL_GetTicks();
	delta = (currentTime - prevTime) / tic;
	prevTime = currentTime;
	timeElapsed += delta * speed;
}

// Sets the game speed to a new given speed
void Timeline::setSpeed(float newSpeed) {
	if (!paused) {
		speed = newSpeed;
	}
}

// Toggles the game pause, setting the game speed to 0 and setting up
// paused time counter, resets speed after unpausing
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

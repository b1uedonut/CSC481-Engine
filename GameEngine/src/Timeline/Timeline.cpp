#pragma once
#include <SDL3/SDL.h>
#include "Timeline.h"

struct Timeline {
	double prevTime;
	double currentTime;
	double elapsedPausedTime;
	double lastPausedTime;
	double timeElapsed = 0;
	double delta = 0;
	double tic = 1000;
	bool paused = false;
	float speed = 1.0;

	void init() {
		prevTime = SDL_GetTicks();
	}

	double getDelta() {
		return delta * speed;
	}

	void update() {
		if (!paused) {
			elapsedPausedTime += (SDL_GetTicks() - lastPausedTime) / tic;
		}

		currentTime = SDL_GetTicks();
		delta = (currentTime - prevTime) / tic;
		prevTime = currentTime;
		timeElapsed += delta * speed;
	}

	void togglePause() {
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
};
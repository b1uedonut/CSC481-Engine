#pragma once
#include <SDL3/SDL.h>
#include <chrono>

// Timeline struct that contains all the timeline variables and
// functions within the struct itself
class Timeline{
public:
	double prevTime = 0;
	double currentTime = 0;
	double elapsedPausedTime = 0;
	double lastPausedTime = 0;
	double timeElapsed = 0;
	double delta = 0;
	double tic = 1000;
	bool paused = false;
	float speed = 1.0;
	
	void init();

	double getDelta();

	void update();

	void setSpeed(float newSpeed);

	void togglePause();
};

// Single timeline instance for usage
extern Timeline* timeLineInstance;
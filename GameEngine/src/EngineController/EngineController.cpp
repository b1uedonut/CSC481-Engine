#include "EngineController.h"
#include "../Event/EventManager.h"

SDL_Renderer* start(int argc, char* argv[1], std::function<void(Event*)> inputEventFunc, std::function<void(Event*)> collisionEventFunc) {

    if (argc > 1 && std::string(argv[1]) == "server") { //Run in command line with the server parameter on the first game engine call. 
        reply_handler(); //We don't run on a seperate thread so that server is seperated from the clients
    }

	running = true; //Start main game loop
	startThreads(); //Start thread pool

    // Initialize the SDL library
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
        return NULL;
    }

    // Create window and renderer
    window = nullptr;
    SDL_Renderer* renderer = nullptr;

    // Initialize the window and renderer using SDL method
    if (!SDL_CreateWindowAndRenderer("Group 5 - Game ", WINDOW_WIDTH, WINDOW_HEIGHT, 0, &window, &renderer)) {
        SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
        SDL_Quit();
        return NULL;
    }

    //Initialize the timeline
    timeLineInstance = new Timeline();
    timeLineInstance->init();

    //Subscribe all the events
    subscribeInputEvent(inputEventFunc);

    if (collisionEventFunc != NULL) //Subscribe custom collision function, if applicable
        subscribeCollisionEvent(collisionEventFunc);
    subscribeCollisionEvent(NULL); //Subscribe default collision function
    subscribeSpawnEvent(NULL); //Subscribe default spawn function
    subscribeDeathEvent(NULL); //Subscribe default death function

    return renderer;
}

void update() {
    keyPressed(); //Find and queue key presses to the event list
    checkCollisions(); //Find and queue collisions to the event list
    timeLineInstance->update(); //Updates the timeline
    updateObjects(timeLineInstance->getDelta()); //Updates all objects
    event.processEvents(); //Processes events
}

void end(SDL_Renderer* renderer) {
	running = false; //End main game loop
	endThreads(); //Destroy thread pool
	destroyObjects(); //Destroy all objects
    SDL_DestroyRenderer(renderer); //Destroy renderer
    SDL_DestroyWindow(window); //Destroy window
}
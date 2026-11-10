#include "EngineController.h"
#include "../Event/EventManager.h"

SDL_Renderer* start(int argc, char* argv[1], std::function<void(Event*)> inputEventFunc, std::function<void(Event*)> collisionEventFunc) {

    if (argc > 1 && std::string(argv[1]) == "server") { //Run in command line with the server parameter on the first game engine call. 
        reply_handler(); //We don't run on a seperate thread so that server is seperated from the clients
    }

	running = true;
	startThreads();

    // Initialize the SDL library
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
        return NULL;
    }

    // Create window and renderer
    window = nullptr;
    SDL_Renderer* renderer = nullptr;

    // Initialize the window and renderer using SDL method
    if (!SDL_CreateWindowAndRenderer("Feeling Loopy", WINDOW_WIDTH, WINDOW_HEIGHT, 0, &window, &renderer)) {
        SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
        SDL_Quit();
        return NULL;
    }

    timeLineInstance = new Timeline();
    timeLineInstance->init();

    //setCollisionFunction(collisionEventFunc);
    subscribeInputEvent(inputEventFunc);
    subscribeCollisionEvent(collisionEventFunc);
    subscribeCollisionEvent(NULL);
    subscribeSpawnEvent();
    subscribeDeathEvent();

    return renderer;
}

void update() {
    keyPressed();
    timeLineInstance->update();
    checkCollisions();
    //SDL_Log("delta: %f", timeLineInstance->getDelta());
    updateObjects(timeLineInstance->getDelta());
    event.processEvents();
}

void end(SDL_Renderer* renderer) {
	running = false;
	endThreads();
	destroyObjects();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
}
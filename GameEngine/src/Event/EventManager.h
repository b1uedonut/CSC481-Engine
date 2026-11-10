// EventManager.h
#pragma once 
#include <functional>    // For std::function, used for event handlers
#include <unordered_map> // For std::unordered_map, to store event listeners
#include <variant>
#include <vector>        
#include <string>       
#include <map>
#include "../Object/Object.h"
#include "../Object/ObjectHandler.h"
#include <queue>

using eventComponent = std::variant<SDL_Scancode, float, Object*>;

class Event {
public:
    const char* name;

    std::map<std::string, eventComponent> eventComponents;

    Event(const char* name) {
        this->name = name;
    }

    template <typename T>
    T getComponent(const std::string& key) {
        return std::get<T>(eventComponents.at(key));
    }
};


void setComponent(Event* obj, const std::string& key, eventComponent value); //set given component for object

bool hasComponent(Event* obj, const std::string& key); //return bool on whether given component key is stored for the object

extern std::list<Event*> events;

// EventManager class: Handles event subscription and emission
// This is a simple event system where components can subscribe to events by name
// and emit events to call all subscribed handlers for that event.
class EventManager {
public:

    using Handler = std::function<void(Event *)>;


    // Subscribe a handler to a specific event
    // eventName: The name of the event (e.g., "CollisionEvent")
    // handler: The function to call when the event is emitted
    void subscribe(const char* name, Handler handler) {
        listeners[name].push_back(handler);
    }

    void queueEvent(Event* event) {
        m_eventQueue.push(event);
    }

    void processEvents() {

        // 1. Get the number of events *currently* in the queue.
        int eventsToProcess = m_eventQueue.size();

        // 2. Only process that many events.
        // This prevents an infinite loop *within this frame*.
        // New events queued by handlers will be processed on the *next* frame.
        for (int i = 0; i < eventsToProcess; ++i) {

            // Get the event from the front of the queue
            Event* newEvent = m_eventQueue.front();
            m_eventQueue.pop(); // Remove it

            // Find the list of handlers for the event
            auto it = listeners.find(newEvent->name);
            if (it != listeners.end()) {
                for (auto& handler : it->second) {
                    handler(newEvent);
                }
            }
        }
    }

private:
    static std::unordered_map<std::string, std::vector<Handler>> listeners;
    static std::queue< Event * > m_eventQueue;

    static Handler inputHandler;
    
};


static EventManager event;
static std::function<void(Object*, Object*)> collisionEventFunction;
//void setCollisionFunction(std::function<void(Object*, Object*)> collisionEventFunc);

void subscribeInputEvent(std::function<void(Event*)>);
void subscribeDeathEvent();
void subscribeCollisionEvent(std::function<void(Event*)>);
void subscribeSpawnEvent();

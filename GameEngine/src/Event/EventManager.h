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

using eventComponent = std::variant<SDL_Scancode>;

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

    // Emit an event, calling all subscribed handlers
    // eventName: The name of the event to emit
    void emit(Event* event) {
        // Find the list of handlers for the event
        auto it = listeners.find(event->name);
        if (it != listeners.end()) {
            for (auto& handler : it->second) {
                handler(event);
            }
        }
    }

private:
    // Map from event names to vectors of handlers
    static std::unordered_map<std::string, std::vector<Handler>> listeners;
};


static EventManager event;

void subscribeInputEvent();
void subscribeDeathEvent();

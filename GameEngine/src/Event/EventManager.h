// EventManager.h
#pragma once 
#include <functional>    // For std::function, used for event handlers
#include <unordered_map> // For std::unordered_map, to store event listeners
#include <variant>
#include <vector>        
#include <string>       
#include <map>
#include "../Object/Object.h"
#include "../EngineController/EngineController.h"

using Component = std::variant<int, float, bool, Sprite*, SDL_FRect*, SDL_Color>;

extern std::list<Event*> events;

class Event {
public:
    const char* name;

    using Handler = std::function<void()>;

    Handler handler;

    std::map<std::string, Component> objComponents;

    Event(const char* name, Handler handler) {
        this->name = name;
        this->handler = handler;
    }

    template <typename T>
    T getComponent(const std::string& key) {
        return std::get<T>(objComponents.at(key));
    }
};


void setComponent(Object* obj, const std::string& key, Component value); //set given component for object

bool hasComponent(Object* obj, const std::string& key); //return bool on whether given component key is stored for the object


// EventManager class: Handles event subscription and emission
// This is a simple event system where components can subscribe to events by name
// and emit events to call all subscribed handlers for that event.
class EventManager {
public:

    using Handler = std::function<void()>;

    // Subscribe a handler to a specific event
    // eventName: The name of the event (e.g., "CollisionEvent")
    // handler: The function to call when the event is emitted
    void subscribe(Event* event) {
        listeners[event->name].push_back(event->handler);
    }

    // Emit an event, calling all subscribed handlers
    // eventName: The name of the event to emit
    void emit(const std::string& eventName) {
        // Find the list of handlers for the event
        auto it = listeners.find(eventName);
        if (it != listeners.end()) {
            for (auto& handler : it->second) {
                handler();  // Call the handler (no arguments passed in this example version)
                // Note: In your game engines, you could pass event data here for custom handling
            }
        }
    }

private:
    // Map from event names to vectors of handlers
    std::unordered_map<std::string, std::vector<Handler>> listeners;
};
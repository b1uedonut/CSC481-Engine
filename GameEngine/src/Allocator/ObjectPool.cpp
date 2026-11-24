#include "ObjectPool.h"
#include <new>  // For placement new
#include <SDL3/SDL.h>

ObjectPool::ObjectPool(int slotSize, int numSlots)
    : alloc(slotSize, numSlots), activeCount(0), capacity(numSlots) {
    // Dynamically allocate the array for tracking active IDs
    activeIDs = new int[numSlots];
}

ObjectPool::~ObjectPool() {
    //// Manually destruct any remaining active Objects
    //for (int i = 0; i < activeCount; ++i) {
    //    int id = activeIDs[i];
    //    Object* object = reinterpret_cast<Object*>(alloc.getPtr(id));
    //    objects.remove(object);
    //    destroyObject(object);
    //}
    //// Free the tracking array
    delete[] activeIDs;
}

Object* ObjectPool::spawn(const char* name, int objectID, int width, int height, float posX, float posY) {
    // Check if the pool is already at capacity
    if (activeCount >= capacity) {
        SDL_Log("ObjectPool FULL! Cannot spawn more Objects.");
        return nullptr;
    }

    // Allocate a memory slot
    int id = alloc.alloc();
    if (id == -1) {
        // This can happen if alloc logic differs from activeCount, a safeguard.
        SDL_Log("Allocator returned -1, pool is full.");
        return nullptr;
    }

    // Get a pointer to the allocated memory
    void* mem = alloc.getPtr(id);

    // Use placement new to construct a Object object at the memory location
    Object* object = new (mem) Object(name, objectID, width, height, posX, posY);
    objects.push_front(object);

    // Add the new Object's ID to the active list
    activeIDs[activeCount++] = id;

    return object;
}

void ObjectPool::update(float dt) {
    //// Iterate through active Objects and update them
    //for (int i = 0; i < activeCount; ) {
    //    int id = activeIDs[i];
    //    Object* object = reinterpret_cast<Object*>(alloc.getPtr(id));

    //    object->update(dt);

    //    // If Object is no longer active, clean it up
    //    if (!object->active) {
    //        // 1. Explicitly call the destructor
    //        object->~Object();
    //        // 2. Free the memory slot
    //        alloc.freeSlot(id);
    //        // 3. Remove from active list using swap-and-pop
    //        activeIDs[i] = activeIDs[activeCount - 1];
    //        activeCount--;
    //        // Do not increment 'i' since we need to check the swapped element
    //    }
    //    else {
    //        i++; // Increment only if no removal occurred
    //    }
    //}
}

void ObjectPool::render(SDL_Renderer* renderer) {
    //// Render all active Objects
    //for (int i = 0; i < activeCount; i++) {
    //    int id = activeIDs[i];
    //    Object* object = reinterpret_cast<Object*>(alloc.getPtr(id));
    //    object->sprite->render(renderer);
    //}
}
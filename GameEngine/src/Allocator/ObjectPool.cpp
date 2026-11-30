#include "ObjectPool.h"
#include <new>  // For placement new
#include <SDL3/SDL.h>

ObjectPool::ObjectPool(int slotSize, int numSlots)
    : alloc(slotSize, numSlots), activeCount(0), capacity(numSlots) {
    // Dynamically allocate the array for tracking active IDs
    activeIDs = new int[numSlots];
}

ObjectPool::~ObjectPool() {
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
    objects.push_front(object); //Push the new object to the list of objects

    // Add the new Object's ID to the active list
    activeIDs[activeCount++] = id;

    return object;
}
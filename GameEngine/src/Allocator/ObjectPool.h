#pragma once
#ifndef ObjectPOOL_HPP
#define ObjectPOOL_HPP

#include "../Object/Object.h"
#include "../Object/ObjectHandler.h"
#include "CustomAllocator.h"

/**
 * ObjectPool: Manages a pool of Objects using a custom allocator
 */
class ObjectPool {
public:
    /**
     * Constructor: Initialize the Object pool
     */
    ObjectPool(int slotSize, int numSlots);

    /**
     * Destructor: Cleans up pool resources
     */
    ~ObjectPool();

    /**
     * Spawn a new Object
     * @return Pointer to new Object, or nullptr if pool is full
     */
    Object* spawn(const char* name, int objectID, int width, int height, float posX, float posY);

    /**
     * Update all active Objects
     */
    void update(float dt);

    /**
     * Render all active Objects
     */
    void render(SDL_Renderer* renderer);

    /**
     * Get pool statistics
     */
    int getActiveCount() const { return activeCount; }
    int getCapacity() const { return capacity; }
    float getUsagePercent() const { return alloc.getUsagePercent(); }

private:
    CustomAllocator alloc;
    int* activeIDs;       // Dynamically allocated array of active IDs
    int activeCount;      // Number of active Objects
    int capacity;         // Total pool capacity
};

#endif // ObjectPOOL_HPP
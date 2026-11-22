// Owner: Sehrish
// SpatialHash: "a city of pigeonholes".
// Space is cut into square cells. Each cell number is turned into a slot.
// Each slot holds a chain (LinkedList) of objects.
#pragma once
#include "types.h"
#include "linked_list.h"
#include "dynamic_array.h"

struct HashEntry {
    int index;
    long long ix;
    long long iy;
    long long iz;
};

class SpatialHash {
private:
    LinkedList<HashEntry>* slots;
    int slotCount;
    int itemCount;
    double cellSize;

    SpatialHash(const SpatialHash&);
    SpatialHash& operator=(const SpatialHash&);

    long long cellNumber(double value) const;
    int slotOf(long long ix, long long iy, long long iz) const;
    void rehash();

public:
    SpatialHash(double cellSizeKm, int startingSlots);
    ~SpatialHash();

    void insert(int index, const Vec3& pos);
    // Gives back the index of every object in the 27 cells around pos.
    void neighbours(const Vec3& pos, DynamicArray<int>& out) const;
    double loadFactor() const;
    int slotsCount() const;
    int size() const;
    void clear();
};

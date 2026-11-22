// Owner: Sehrish
#include "spatial_hash.h"
#include <cmath>

SpatialHash::SpatialHash(double cellSizeKm, int startingSlots) {
    cellSize = cellSizeKm;
    slotCount = startingSlots;
    itemCount = 0;
    slots = new LinkedList<HashEntry>[slotCount];
}

SpatialHash::~SpatialHash() {
    delete[] slots;
}

long long SpatialHash::cellNumber(double value) const {
    return (long long)std::floor(value / cellSize);
}

int SpatialHash::slotOf(long long ix, long long iy, long long iz) const {
    long long h = (ix * 73856093LL) ^ (iy * 19349663LL) ^ (iz * 83492791LL);
    long long m = h % slotCount;
    if (m < 0) {
        m += slotCount;
    }
    return (int)m;
}

double SpatialHash::loadFactor() const {
    return (double)itemCount / (double)slotCount;
}

int SpatialHash::slotsCount() const {
    return slotCount;
}

int SpatialHash::size() const {
    return itemCount;
}

void SpatialHash::rehash() {
    LinkedList<HashEntry>* oldSlots = slots;
    int oldCount = slotCount;

    slotCount = oldCount * 2 + 1;
    slots = new LinkedList<HashEntry>[slotCount];

    for (int s = 0; s < oldCount; s++) {
        ListNode<HashEntry>* cur = oldSlots[s].first();
        while (cur != 0) {
            int newSlot = slotOf(cur->value.ix, cur->value.iy, cur->value.iz);
            slots[newSlot].pushFront(cur->value);
            cur = cur->next;
        }
    }
    delete[] oldSlots;
}

void SpatialHash::insert(int index, const Vec3& pos) {
    HashEntry e;
    e.index = index;
    e.ix = cellNumber(pos.x);
    e.iy = cellNumber(pos.y);
    e.iz = cellNumber(pos.z);
    slots[slotOf(e.ix, e.iy, e.iz)].pushFront(e);
    itemCount++;
    if (loadFactor() > 0.75) {
        rehash();
    }
}

void SpatialHash::neighbours(const Vec3& pos, DynamicArray<int>& out) const {
    long long cx = cellNumber(pos.x);
    long long cy = cellNumber(pos.y);
    long long cz = cellNumber(pos.z);

    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            for (int dz = -1; dz <= 1; dz++) {
                long long nx = cx + dx;
                long long ny = cy + dy;
                long long nz = cz + dz;
                ListNode<HashEntry>* cur = slots[slotOf(nx, ny, nz)].first();
                while (cur != 0) {
                    if (cur->value.ix == nx && cur->value.iy == ny && cur->value.iz == nz) {
                        out.pushBack(cur->value.index);
                    }
                    cur = cur->next;
                }
            }
        }
    }
}

void SpatialHash::clear() {
    for (int s = 0; s < slotCount; s++) {
        slots[s].clear();
    }
    itemCount = 0;
}

// Owner: Sehrish
#include "screener.h"
#include "spatial_hash.h"
#include "vec3.h"

void screenStep(const DynamicArray<Vec3>& pos, const DynamicArray<int>& valid,
                double cellSize, int step, DynamicArray<Pair>& out) {
    SpatialHash table(cellSize, 101);

    for (int i = 0; i < pos.size(); i++) {
        if (valid[i] == 1) {
            table.insert(i, pos[i]);
        }
    }

    DynamicArray<int> near;
    for (int i = 0; i < pos.size(); i++) {
        if (valid[i] != 1) {
            continue;
        }
        near.clear();
        table.neighbours(pos[i], near);
        for (int k = 0; k < near.size(); k++) {
            int j = near[k];
            if (j > i) {
                double d = length(subtract(pos[i], pos[j]));
                if (d < cellSize) {
                    Pair p;
                    p.a = i;
                    p.b = j;
                    p.step = step;
                    out.pushBack(p);
                }
            }
        }
    }
}

void bruteForceStep(const DynamicArray<Vec3>& pos, const DynamicArray<int>& valid,
                    double limit, int step, DynamicArray<Pair>& out) {
    for (int i = 0; i < pos.size(); i++) {
        if (valid[i] != 1) {
            continue;
        }
        for (int j = i + 1; j < pos.size(); j++) {
            if (valid[j] != 1) {
                continue;
            }
            double d = length(subtract(pos[i], pos[j]));
            if (d < limit) {
                Pair p;
                p.a = i;
                p.b = j;
                p.step = step;
                out.pushBack(p);
            }
        }
    }
}

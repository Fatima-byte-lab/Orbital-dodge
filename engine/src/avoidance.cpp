// Owner: Fatima
#include "avoidance.h"
#include "refine.h"
#include "safety_check.h"

void setupBurnChoices(SearchData& data) {
    data.burnTimes[0] = data.eventTime * 0.25;
    data.burnTimes[1] = data.eventTime * 0.50;
    data.burnTimes[2] = data.eventTime * 0.75;
    data.directions[0] = 1;
    data.directions[1] = -1;
    data.sizes[0] = 0.1;
    data.sizes[1] = 0.2;
    data.sizes[2] = 0.5;
}

// Tries one complete burn and records the result.
static bool tryBurn(const Burn& burn, SearchData& data) {
    OrbitPredictor moved = (*data.predictors)[data.satIndex];
    moved.setBurn(burn.time, burn.direction * burn.size / 1000.0);   // m/s to km/s

    // New miss distance for the event we want to avoid.
    Event ev;
    double t0 = data.eventTime - 2.0 * data.stepSeconds;
    double t1 = data.eventTime + 2.0 * data.stepSeconds;
    findClosestApproach(moved, data.satIndex, (*data.predictors)[data.partnerIndex],
                        data.partnerIndex, t0, t1, 1.0e9, ev);

    BurnTry record;
    record.burn = burn;
    record.newMiss = ev.miss;
    record.accepted = 0;

    if (ev.miss > data.missLimit) {
        // Far enough away. Now check that no new close approach appears.
        bool bad = hasNewCloseApproach(moved, data.satIndex, *data.predictors,
                                       data.partnerIndex, burn.time, data.windowEnd,
                                       data.stepSeconds, data.cellSize, data.missLimit);
        if (!bad) {
            record.accepted = 1;
        }
    }
    data.tries.pushBack(record);
    if (record.accepted == 1) {
        data.accepted = burn;
        return true;
    }
    return false;
}

bool searchBurn(int level, Burn& current, SearchData& data) {
    if (level == 0) {
        for (int i = 0; i < 3; i++) {
            current.time = data.burnTimes[i];
            if (searchBurn(1, current, data)) {
                return true;
            }
        }
        return false;
    }

    if (level == 1) {
        for (int i = 0; i < 2; i++) {
            current.direction = data.directions[i];

            // Prune: even the biggest burn here cannot move the satellite far enough.
            double biggest = data.sizes[2] / 1000.0;
            double slide = 3.0 * biggest * (data.eventTime - current.time);
            if (slide < data.missLimit * 0.5) {
                continue;
            }
            if (searchBurn(2, current, data)) {
                return true;
            }
        }
        return false;
    }

    // Level 2: try the sizes, smallest first.
    for (int i = 0; i < 3; i++) {
        current.size = data.sizes[i];
        if (tryBurn(current, data)) {
            return true;
        }
        // Not safe: go back (backtrack) and try the next size.
    }
    return false;
}

void makeManeuverRecords(const SearchData& data, int eventId, int satId,
                         DynamicArray<ManeuverRecord>& out) {
    for (int i = 0; i < data.tries.size(); i++) {
        ManeuverRecord m;
        m.eventId = eventId;
        m.satId = satId;
        m.burnT = data.tries[i].burn.time;
        m.dv = data.tries[i].burn.size;
        if (data.tries[i].burn.direction > 0) {
            m.direction = "PROGRADE";
        } else {
            m.direction = "RETROGRADE";
        }
        m.newMiss = data.tries[i].newMiss;
        if (data.tries[i].accepted == 1) {
            m.status = "ACCEPTED";
        } else {
            m.status = "REJECTED";
        }
        out.pushBack(m);
    }
}

// Owner: Fatima (the recursion) and Sehrish (the safety check)
// Search for a safe burn with backtracking.
// Level 0 picks the burn time, level 1 picks the direction, level 2 picks the size.
#pragma once
#include "types.h"
#include "dynamic_array.h"
#include "sgp4_wrapper.h"

struct Burn {
    double time;        // seconds
    int direction;      // +1 = PROGRADE, -1 = RETROGRADE
    double size;        // metres per second
};

struct BurnTry {
    Burn burn;
    double newMiss;
    int accepted;       // 1 = safe, 0 = rejected
};

struct SearchData {
    const DynamicArray<OrbitPredictor>* predictors;
    int satIndex;               // the protected satellite
    int partnerIndex;           // the other object of the event
    double eventTime;
    double windowEnd;
    double stepSeconds;
    double cellSize;
    double missLimit;           // a burn is safe if the new miss distance is bigger than this
    double burnTimes[3];
    int directions[2];
    double sizes[3];
    DynamicArray<BurnTry> tries;
    Burn accepted;
};

// Fills burnTimes, directions and sizes from the event time.
void setupBurnChoices(SearchData& data);

// The recursive search. Gives back true when a safe burn is found (in data.accepted).
bool searchBurn(int level, Burn& current, SearchData& data);

// Turns the list of tries into lines for maneuvers.csv.
void makeManeuverRecords(const SearchData& data, int eventId, int satId,
                         DynamicArray<ManeuverRecord>& out);

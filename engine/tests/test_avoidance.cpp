#include <iostream>
#include "avoidance.h"
#include "tle_loader.h"
#include "sgp4_wrapper.h"

int main() {
    DynamicArray<Object> objects;
    Logger log;
    int skipped = 0;
    int loaded = loadCatalog("data/sample_catalog.txt", objects, log, skipped);
    if (loaded < 6) {
        std::cout << "FAIL: sample catalog is loaded (run from the main Orbital-dodge folder)" << std::endl;
        return 1;
    }
    double startJulian = tleEpochJulian(objects[0]);
    DynamicArray<OrbitPredictor> predictors;
    for (int i = 0; i < objects.size(); i++) {
        OrbitPredictor p;
        p.setup(objects[i], startJulian);
        predictors.pushBack(p);
    }

    // A RED event of PAKSAT-DEMO (index 0) and the debris (index 1) at t = 13999.9 s.
    SearchData data;
    data.predictors = &predictors;
    data.satIndex = 0;
    data.partnerIndex = 1;
    data.eventTime = 13999.9;
    data.windowEnd = 86400.0;
    data.stepSeconds = 30.0;
    data.cellSize = 300.0;
    data.missLimit = 10.0;
    setupBurnChoices(data);

    if (data.burnTimes[0] < data.burnTimes[1] && data.burnTimes[1] < data.burnTimes[2] && data.burnTimes[2] < data.eventTime)
        std::cout << "PASS: burn times are before the event" << std::endl;
    else std::cout << "FAIL: burn times are before the event" << std::endl;

    Burn current;
    current.time = 0;
    current.direction = 1;
    current.size = 0;
    bool ok = searchBurn(0, current, data);
    if (ok) std::cout << "PASS: a safe burn is found" << std::endl;
    else std::cout << "FAIL: a safe burn is found" << std::endl;

    if (data.tries.size() >= 1 && data.tries[data.tries.size() - 1].accepted == 1) std::cout << "PASS: the last try is the accepted one" << std::endl;
    else std::cout << "FAIL: the last try is the accepted one" << std::endl;

    if (data.accepted.size > 0 && data.accepted.time > 0 && data.accepted.time < data.eventTime)
        std::cout << "PASS: the accepted burn has a size and a time before the event" << std::endl;
    else std::cout << "FAIL: the accepted burn has a size and a time before the event" << std::endl;

    bool allOk = true;
    for (int i = 0; i < data.tries.size(); i++) {
        if (data.tries[i].accepted == 1 && data.tries[i].newMiss <= data.missLimit) allOk = false;
        if (data.tries[i].accepted == 0 && i == data.tries.size() - 1) allOk = false;
    }
    if (allOk) std::cout << "PASS: accepted burns have a new miss distance above the limit" << std::endl;
    else std::cout << "FAIL: accepted burns have a new miss distance above the limit" << std::endl;

    // The records for maneuvers.csv
    DynamicArray<ManeuverRecord> records;
    makeManeuverRecords(data, 2, 1, records);
    if (records.size() == data.tries.size() && records[records.size() - 1].status == "ACCEPTED" && records[0].eventId == 2)
        std::cout << "PASS: maneuver records are made" << std::endl;
    else std::cout << "FAIL: maneuver records are made" << std::endl;

    // An event very early in the window: the burn would be too late. The search must stop early.
    SearchData early;
    early.predictors = &predictors;
    early.satIndex = 0;
    early.partnerIndex = 1;
    early.eventTime = 2631.0;
    early.windowEnd = 86400.0;
    early.stepSeconds = 30.0;
    early.cellSize = 300.0;
    early.missLimit = 10.0;
    setupBurnChoices(early);
    Burn c2;
    c2.time = 0;
    c2.direction = 1;
    c2.size = 0;
    if (!searchBurn(0, c2, early) && early.tries.size() == 0) std::cout << "PASS: too late for a burn, the search is pruned (no tries)" << std::endl;
    else std::cout << "FAIL: too late for a burn, the search is pruned" << std::endl;

    return 0;
}
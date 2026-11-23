// Owner: Sehrish
// The director of the play. main() does no hard work.
// It calls the other modules in the right order (the ten steps of section 4).
#include <iostream>
#include <string>
#include <ctime>
#include "types.h"
#include "vec3.h"
#include "dynamic_array.h"
#include "settings.h"
#include "logger.h"
#include "tle_loader.h"
#include "sgp4_wrapper.h"
#include "screener.h"
#include "refine.h"
#include "risk.h"
#include "min_heap.h"
#include "avl_tree.h"
#include "sorting.h"
#include "graph.h"
#include "avoidance.h"
#include "decision_deadline.h"
#include "file_output.h"
#include "rescreen.h"
#include "benchmark.h"

// Adds an event to the list. If the same pair is already there from a nearby step,
// only the one with the smaller miss distance is kept.
static void addEvent(DynamicArray<Event>& events, const Event& e, double step) {
    for (int i = 0; i < events.size(); i++) {
        bool samePair = (events[i].a == e.a && events[i].b == e.b) ||
                        (events[i].a == e.b && events[i].b == e.a);
        double gap = events[i].t - e.t;
        if (gap < 0) gap = -gap;
        if (samePair && gap < 3.0 * step) {
            if (e.miss < events[i].miss) {
                events[i] = e;
            }
            return;
        }
    }
    events.pushBack(e);
}

int main(int argc, char* argv[]) {
    // Option: orbital_dodge.exe benchmark
    if (argc > 1 && std::string(argv[1]) == "benchmark") {
        std::cout << "Screening benchmark:" << std::endl;
        runScreeningBenchmark("output/benchmark.csv");
        std::cout << "Sorting benchmark:" << std::endl;
        runSortingBenchmark("output/benchmark_sort.csv");
        std::cout << "Saved output/benchmark.csv and output/benchmark_sort.csv" << std::endl;
        return 0;
    }

    std::string catalogPath = "data/sample_catalog.txt";
    if (argc > 1) {
        catalogPath = argv[1];
    }
    std::clock_t startClock = std::clock();

    // ---- Step 1: settings and catalog ----
    Settings settings;
    if (!settings.load("data/settings.txt")) {
        std::cout << "Could not read data/settings.txt. Using default settings." << std::endl;
    }
    Logger log;
    log.open("output/log.txt");

    DynamicArray<Object> objects;
    int skipped = 0;
    int loaded = loadCatalog(catalogPath, objects, log, skipped);
    std::cout << "Step 1: loaded " << loaded << " objects, skipped " << skipped
              << " bad records." << std::endl;
    if (loaded == 0) {
        std::cout << "No objects to work with. Stopping." << std::endl;
        return 1;
    }

       // ---- Step 2: set up the orbit predictors (real SGP4) ----
    // The window starts at the newest TLE epoch in the catalog, so every
    // object is predicted forward in time from its own epoch.
    double startJulian = -1;
    int newest = 0;
    for (int i = 0; i < objects.size(); i++) {
        double jd = tleEpochJulian(objects[i]);
        if (jd > startJulian) {
            startJulian = jd;
            newest = i;
        }
    }
    std::cout << "Step 2: the window starts at " << tleEpochText(objects[newest])
              << " (the newest TLE epoch)." << std::endl;

    DynamicArray<OrbitPredictor> predictors;
    int unusable = 0;
    for (int i = 0; i < objects.size(); i++) {
        OrbitPredictor p;
        p.setup(objects[i], startJulian);
        if (!p.isWorking()) {
            unusable++;
            log.write("Object " + objects[i].name + ": SGP4 cannot use this record");
        }
        predictors.pushBack(p);
    }
        if (unusable > 0) {
        std::cout << "         " << unusable << " object(s) cannot be used (see output/log.txt)." << std::endl;
    }    double windowSeconds = settings.windowHours * 3600.0;
    double step = settings.timeStepSeconds;
    int steps = (int)(windowSeconds / step) + 1;
    // ---- Steps 2, 3 and 4: for every time step predict, screen, refine ----
    DynamicArray<Event> found;
    int candidateCount = 0;

    for (int k = 0; k < steps; k++) {
        double t = k * step;

        DynamicArray<Vec3> pos;
        DynamicArray<int> valid;
        for (int i = 0; i < objects.size(); i++) {
            Vec3 p, v;
            bool ok = predictors[i].getState(t, p, v);
            if (!ok) {
                p = makeVec(0, 0, 0);
            }
            pos.pushBack(p);
            valid.pushBack(ok ? 1 : 0);
        }

        DynamicArray<Pair> candidates;
        screenStep(pos, valid, settings.cellSizeKm, k, candidates);
        candidateCount = candidateCount + candidates.size();

        for (int c = 0; c < candidates.size(); c++) {
            int ia = candidates[c].a;
            int ib = candidates[c].b;
            double t0 = t - step;
            if (t0 < 0) t0 = 0;
            double t1 = t + step;
            if (t1 > windowSeconds) t1 = windowSeconds;

            Event e;
            if (findClosestApproach(predictors[ia], objects[ia].id, predictors[ib], objects[ib].id,
                                    t0, t1, settings.missLimitKm, e)) {
                addEvent(found, e, step);
            }
        }
    }
    std::cout << "Steps 2-4: " << steps << " time steps, " << candidateCount
              << " candidate pairs, " << found.size() << " close approaches." << std::endl;

    // ---- Step 5: risk, level and ranking with the min-heap ----
    MinHeap<Event> heap(eventComesFirst);
    for (int i = 0; i < found.size(); i++) {
        Event e = found[i];
        e.risk = computeRisk(e.miss, settings.uncertaintyKm, COMBINED_RADIUS_KM);
        e.level = classify(e.risk, settings.redLimit, settings.yellowLimit);
        heap.push(e);
    }
    DynamicArray<Event> ranked;
    Event top;
    while (heap.pop(top)) {
        top.id = ranked.size() + 1;
        ranked.pushBack(top);
    }

    // The same list sorted by merge sort must give the same order as the heap.
    DynamicArray<Event> merged = ranked;
    mergeSortEvents(merged);
    bool sameOrder = true;
    for (int i = 0; i < ranked.size(); i++) {
        if (ranked[i].id != merged[i].id) sameOrder = false;
    }
    std::cout << "Step 5: ranked " << ranked.size() << " events. Heap order and merge sort order match: "
              << (sameOrder ? "yes" : "NO") << std::endl;

    // ---- Step 6: AVL tree ----
    AvlTree tree;
    for (int i = 0; i < ranked.size(); i++) {
        tree.insert(ranked[i]);
    }
    DynamicArray<Event> firstHour;
    tree.rangeQuery(0, 3600, firstHour);
    std::cout << "Step 6: AVL tree has " << tree.size() << " events, height " << tree.treeHeight()
              << ", " << firstHour.size() << " event(s) in the first hour." << std::endl;

    // ---- Report ----
    std::cout << std::endl << "Ranked close approaches (most dangerous first):" << std::endl;
    for (int i = 0; i < ranked.size(); i++) {
        const Event& e = ranked[i];
        double deadline = computeDeadline(e.t, settings.leadTimeHours * 3600.0);
        std::cout << "  #" << e.id << " " << levelName(e.level) << "  "
                  << objects[e.a - 1].name << " / " << objects[e.b - 1].name
                  << "  t=" << e.t << " s  miss=" << e.miss << " km  risk=" << e.risk
                  << "  act before t=" << deadline << " s" << std::endl;
    }
    std::cout << std::endl;

    // ---- Step 7: graph, BFS and DFS ----
    Graph graph(objects.size() + 1);
    for (int i = 0; i < ranked.size(); i++) {
        graph.addEdge(ranked[i].a, ranked[i].b);
    }
    int root = 0;
    for (int i = 0; i < ranked.size(); i++) {
        if (objects[ranked[i].a - 1].isProtected == 1) { root = ranked[i].a; break; }
        if (objects[ranked[i].b - 1].isProtected == 1) { root = ranked[i].b; break; }
    }
    if (root == 0 && ranked.size() > 0) {
        root = ranked[0].a;
    }
    DynamicArray<int> levels;
    if (root != 0) {
        graph.bfs(root, levels);
        std::cout << "Step 7: BFS from object " << root << " (" << objects[root - 1].name
                  << ") reached:" << std::endl;
        for (int i = 1; i < levels.size(); i++) {
            if (levels[i] > 0) {
                std::cout << "  level " << levels[i] << ": " << objects[i - 1].name << std::endl;
            }
        }
    }
    graph.printClusters();
    std::cout << std::endl;

    // ---- Step 8: avoidance burns for RED events on protected satellites ----
    DynamicArray<ManeuverRecord> maneuvers;
    for (int i = 0; i < ranked.size(); i++) {
        const Event& e = ranked[i];
        if (e.level != 2) continue;

        int satIndex = -1;
        int partnerIndex = -1;
        if (objects[e.a - 1].isProtected == 1) { satIndex = e.a - 1; partnerIndex = e.b - 1; }
        else if (objects[e.b - 1].isProtected == 1) { satIndex = e.b - 1; partnerIndex = e.a - 1; }
        if (satIndex == -1) {
            std::cout << "Step 8: event #" << e.id << " is RED but no protected satellite is in it. Report only." << std::endl;
            continue;
        }

        SearchData data;
        data.predictors = &predictors;
        data.satIndex = satIndex;
        data.partnerIndex = partnerIndex;
        data.eventTime = e.t;
        data.windowEnd = windowSeconds;
        data.stepSeconds = step;
        data.cellSize = settings.cellSizeKm;
        data.missLimit = settings.missLimitKm;
        setupBurnChoices(data);

        Burn current;
        current.time = 0;
        current.direction = 1;
        current.size = 0;
        bool ok = searchBurn(0, current, data);
        makeManeuverRecords(data, e.id, objects[satIndex].id, maneuvers);

        if (ok) {
            std::cout << "Step 8: event #" << e.id << " - safe burn found for " << objects[satIndex].name
                      << ": " << data.accepted.size << " m/s "
                      << (data.accepted.direction > 0 ? "PROGRADE" : "RETROGRADE")
                      << " at t=" << data.accepted.time << " s (tried " << data.tries.size()
                      << " burns)." << std::endl;
        } else {
            std::cout << "Step 8: event #" << e.id << " - no safe burn found (tried "
                      << data.tries.size() << ")." << std::endl;
        }
    }

    // ---- Step 9: write the files ----
    // Positions: every protected object and every object in an event, at every time step.
    DynamicArray<int> needed;
    for (int i = 0; i < objects.size(); i++) {
        needed.pushBack(objects[i].isProtected);
    }
    for (int i = 0; i < ranked.size(); i++) {
        needed[ranked[i].a - 1] = 1;
        needed[ranked[i].b - 1] = 1;
    }
    DynamicArray<Sample> samples;
    for (int k = 0; k < steps; k++) {
        double t = k * step;
        for (int i = 0; i < objects.size(); i++) {
            if (needed[i] != 1) continue;
            Vec3 p, v;
            if (predictors[i].getState(t, p, v)) {
                Sample s;
                s.id = objects[i].id;
                s.t = t;
                s.pos = p;
                samples.pushBack(s);
            }
        }
    }

    double seconds = (double)(std::clock() - startClock) / CLOCKS_PER_SEC;
    writeObjectsCsv("output/objects.csv", objects);
    writePositionsCsv("output/positions.csv", samples);
    writeEventsCsv("output/events.csv", ranked);
    writeBfsCsv("output/bfs_levels.csv", root, levels);
    writeManeuversCsv("output/maneuvers.csv", maneuvers);
    writeSummaryJson("output/summary.json", loaded, skipped, steps, candidateCount,
                     ranked.size(), seconds, settings.windowHours, step, settings.cellSizeKm);
    std::cout << "Step 9: files written to the output folder (run took " << seconds << " s)." << std::endl;

    // ---- Re-screening: compare with the previous run, if there is one ----
    DynamicArray<Event> previous;
    if (loadEventsCsv("output/events_previous.csv", previous)) {
        std::cout << "Comparing with output/events_previous.csv:" << std::endl;
        int added, gone, changed;
        compareRuns(previous, ranked, added, gone, changed);
    } else {
        std::cout << "No output/events_previous.csv found. To try re-screening, copy"
                  << " output/events.csv to output/events_previous.csv and run again." << std::endl;
    }

    std::cout << "Done. Open the Unity viewer to see the result (step 10)." << std::endl;
    return 0;
}

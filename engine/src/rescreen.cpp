// Owner: Fatima
#include "rescreen.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <cstdlib>

bool loadEventsCsv(const std::string& path, DynamicArray<Event>& events) {
    std::ifstream file(path.c_str());
    if (!file.is_open()) {
        return false;
    }
    events.clear();

    std::string line;
    std::getline(file, line);                 // the header line

    while (std::getline(file, line)) {
        if (line.size() == 0) continue;

        std::string parts[7];
        std::stringstream words(line);
        int n = 0;
        std::string word;
        while (n < 7 && std::getline(words, word, ',')) {
            parts[n] = word;
            n++;
        }
        if (n < 7) continue;

        Event e;
        e.id = std::atoi(parts[0].c_str());
        e.t = std::atof(parts[1].c_str());
        e.a = std::atoi(parts[2].c_str());
        e.b = std::atoi(parts[3].c_str());
        e.miss = std::atof(parts[4].c_str());
        e.risk = std::atof(parts[5].c_str());
        e.relSpeed = 0;
        e.level = 0;
        if (parts[6].find("RED") != std::string::npos) e.level = 2;
        if (parts[6].find("YELLOW") != std::string::npos) e.level = 1;
        events.pushBack(e);
    }
    return true;
}

static bool samePair(const Event& x, const Event& y) {
    if (x.a == y.a && x.b == y.b) return true;
    if (x.a == y.b && x.b == y.a) return true;
    return false;
}

void compareRuns(const DynamicArray<Event>& oldEvents, const DynamicArray<Event>& newEvents,
                 int& added, int& gone, int& changed) {
    added = 0;
    gone = 0;
    changed = 0;

    for (int i = 0; i < newEvents.size(); i++) {
        int found = -1;
        for (int j = 0; j < oldEvents.size(); j++) {
            if (samePair(newEvents[i], oldEvents[j])) {
                found = j;
                break;
            }
        }
        if (found == -1) {
            added++;
            std::cout << "  NEW:     objects " << newEvents[i].a << " and " << newEvents[i].b
                      << ", miss " << newEvents[i].miss << " km" << std::endl;
        } else if (newEvents[i].level != oldEvents[found].level) {
            changed++;
            std::cout << "  CHANGED: objects " << newEvents[i].a << " and " << newEvents[i].b
                      << ", level " << oldEvents[found].level << " -> " << newEvents[i].level << std::endl;
        }
    }

    for (int j = 0; j < oldEvents.size(); j++) {
        bool stillThere = false;
        for (int i = 0; i < newEvents.size(); i++) {
            if (samePair(newEvents[i], oldEvents[j])) {
                stillThere = true;
                break;
            }
        }
        if (!stillThere) {
            gone++;
            std::cout << "  GONE:    objects " << oldEvents[j].a << " and " << oldEvents[j].b << std::endl;
        }
    }
    std::cout << "Re-screening: " << added << " new, " << gone << " gone, "
              << changed << " changed level." << std::endl;
}

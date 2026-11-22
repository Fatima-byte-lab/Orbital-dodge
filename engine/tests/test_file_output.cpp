#include <iostream>
#include <fstream>
#include <string>
#include "file_output.h"

static std::string lineOf(const std::string& path, int number) {
    std::ifstream in(path.c_str());
    std::string line;
    for (int i = 0; i < number; i++) {
        std::getline(in, line);
    }
    return line;
}

int main() {
    Object o;
    o.id = 1;
    o.name = "PAKSAT-DEMO";
    o.type = "PAYLOAD";
    o.isProtected = 1;
    DynamicArray<Object> objects;
    objects.pushBack(o);
    if (writeObjectsCsv("output/test_objects.csv", objects)) std::cout << "PASS: objects file is written" << std::endl;
    else std::cout << "FAIL: objects file is written" << std::endl;
    if (lineOf("output/test_objects.csv", 1) == "object_id,name,type,protected" && lineOf("output/test_objects.csv", 2) == "1,PAKSAT-DEMO,PAYLOAD,1")
        std::cout << "PASS: objects.csv header and row" << std::endl;
    else std::cout << "FAIL: objects.csv header and row" << std::endl;

    Sample s;
    s.id = 1;
    s.t = 30;
    s.pos.x = 7000.5;
    s.pos.y = -12.25;
    s.pos.z = 0;
    DynamicArray<Sample> samples;
    samples.pushBack(s);
    writePositionsCsv("output/test_positions.csv", samples);
    if (lineOf("output/test_positions.csv", 1) == "object_id,t_seconds,x_km,y_km,z_km" && lineOf("output/test_positions.csv", 2) == "1,30.000,7000.500,-12.250,0.000")
        std::cout << "PASS: positions.csv header and row" << std::endl;
    else std::cout << "FAIL: positions.csv header and row: " << lineOf("output/test_positions.csv", 2) << std::endl;

    Event e;
    e.id = 1;
    e.t = 2900;
    e.a = 1;
    e.b = 2;
    e.miss = 5;
    e.relSpeed = 3;
    e.risk = 0.00025;
    e.level = 2;
    DynamicArray<Event> events;
    events.pushBack(e);
    writeEventsCsv("output/test_events.csv", events);
    if (lineOf("output/test_events.csv", 1) == "event_id,t_seconds,object_a,object_b,miss_km,risk,level" && lineOf("output/test_events.csv", 2) == "1,2900,1,2,5,0.00025,RED")
        std::cout << "PASS: events.csv header and row" << std::endl;
    else std::cout << "FAIL: events.csv header and row: " << lineOf("output/test_events.csv", 2) << std::endl;

    DynamicArray<int> levels;
    levels.pushBack(-1);
    levels.pushBack(0);
    levels.pushBack(1);
    levels.pushBack(-1);
    writeBfsCsv("output/test_bfs.csv", 1, levels);
    if (lineOf("output/test_bfs.csv", 1) == "root_object,object_id,level" && lineOf("output/test_bfs.csv", 2) == "1,1,0" && lineOf("output/test_bfs.csv", 3) == "1,2,1" && lineOf("output/test_bfs.csv", 4) == "")
        std::cout << "PASS: bfs_levels.csv skips objects that were not reached" << std::endl;
    else std::cout << "FAIL: bfs_levels.csv skips objects that were not reached" << std::endl;

    ManeuverRecord m;
    m.eventId = 1;
    m.satId = 1;
    m.burnT = 1450;
    m.dv = 0.1;
    m.direction = "PROGRADE";
    m.newMiss = 35;
    m.status = "ACCEPTED";
    DynamicArray<ManeuverRecord> list;
    list.pushBack(m);
    writeManeuversCsv("output/test_maneuvers.csv", list);
    if (lineOf("output/test_maneuvers.csv", 1) == "event_id,satellite_id,burn_t_seconds,dv_m_s,direction,new_miss_km,status" && lineOf("output/test_maneuvers.csv", 2) == "1,1,1450,0.1,PROGRADE,35,ACCEPTED")
        std::cout << "PASS: maneuvers.csv header and row" << std::endl;
    else std::cout << "FAIL: maneuvers.csv header and row: " << lineOf("output/test_maneuvers.csv", 2) << std::endl;

    writeSummaryJson("output/test_summary.json", 30, 0, 721, 195, 23, 0.5, 6, 30, 300);
    if (lineOf("output/test_summary.json", 1) == "{" && lineOf("output/test_summary.json", 2) == "  \"objects_loaded\": 30,")
        std::cout << "PASS: summary.json" << std::endl;
    else std::cout << "FAIL: summary.json" << std::endl;

    if (!writeEventsCsv("no_such_folder/x.csv", events)) std::cout << "PASS: writing to a missing folder gives false" << std::endl;
    else std::cout << "FAIL: writing to a missing folder gives false" << std::endl;

    return 0;
}
#include <iostream>
#include <fstream>
#include <string>
#include "file_output.h"

static std::string lineOf(const std::string& path, int number) {
    std::ifstream in(path.c_str());
    std::string line;
    for (int i = 0; i < number; i++) {
        std::getline(in, line);
    }
    return line;
}

int main() {
    Object o;
    o.id = 1;
    o.name = "PAKSAT-DEMO";
    o.type = "PAYLOAD";
    o.isProtected = 1;
    DynamicArray<Object> objects;
    objects.pushBack(o);
    if (writeObjectsCsv("output/test_objects.csv", objects)) std::cout << "PASS: objects file is written" << std::endl;
    else std::cout << "FAIL: objects file is written" << std::endl;
    if (lineOf("output/test_objects.csv", 1) == "object_id,name,type,protected" && lineOf("output/test_objects.csv", 2) == "1,PAKSAT-DEMO,PAYLOAD,1")
        std::cout << "PASS: objects.csv header and row" << std::endl;
    else std::cout << "FAIL: objects.csv header and row" << std::endl;

    Sample s;
    s.id = 1;
    s.t = 30;
    s.pos.x = 7000.5;
    s.pos.y = -12.25;
    s.pos.z = 0;
    DynamicArray<Sample> samples;
    samples.pushBack(s);
    writePositionsCsv("output/test_positions.csv", samples);
    if (lineOf("output/test_positions.csv", 1) == "object_id,t_seconds,x_km,y_km,z_km" && lineOf("output/test_positions.csv", 2) == "1,30.000,7000.500,-12.250,0.000")
        std::cout << "PASS: positions.csv header and row" << std::endl;
    else std::cout << "FAIL: positions.csv header and row: " << lineOf("output/test_positions.csv", 2) << std::endl;

    Event e;
    e.id = 1;
    e.t = 2900;
    e.a = 1;
    e.b = 2;
    e.miss = 5;
    e.relSpeed = 3;
    e.risk = 0.00025;
    e.level = 2;
    DynamicArray<Event> events;
    events.pushBack(e);
    writeEventsCsv("output/test_events.csv", events);
    if (lineOf("output/test_events.csv", 1) == "event_id,t_seconds,object_a,object_b,miss_km,risk,level" && lineOf("output/test_events.csv", 2) == "1,2900,1,2,5,0.00025,RED")
        std::cout << "PASS: events.csv header and row" << std::endl;
    else std::cout << "FAIL: events.csv header and row: " << lineOf("output/test_events.csv", 2) << std::endl;

    DynamicArray<int> levels;
    levels.pushBack(-1);
    levels.pushBack(0);
    levels.pushBack(1);
    levels.pushBack(-1);
    writeBfsCsv("output/test_bfs.csv", 1, levels);
    if (lineOf("output/test_bfs.csv", 1) == "root_object,object_id,level" && lineOf("output/test_bfs.csv", 2) == "1,1,0" && lineOf("output/test_bfs.csv", 3) == "1,2,1" && lineOf("output/test_bfs.csv", 4) == "")
        std::cout << "PASS: bfs_levels.csv skips objects that were not reached" << std::endl;
    else std::cout << "FAIL: bfs_levels.csv skips objects that were not reached" << std::endl;

    ManeuverRecord m;
    m.eventId = 1;
    m.satId = 1;
    m.burnT = 1450;
    m.dv = 0.1;
    m.direction = "PROGRADE";
    m.newMiss = 35;
    m.status = "ACCEPTED";
    DynamicArray<ManeuverRecord> list;
    list.pushBack(m);
    writeManeuversCsv("output/test_maneuvers.csv", list);
    if (lineOf("output/test_maneuvers.csv", 1) == "event_id,satellite_id,burn_t_seconds,dv_m_s,direction,new_miss_km,status" && lineOf("output/test_maneuvers.csv", 2) == "1,1,1450,0.1,PROGRADE,35,ACCEPTED")
        std::cout << "PASS: maneuvers.csv header and row" << std::endl;
    else std::cout << "FAIL: maneuvers.csv header and row: " << lineOf("output/test_maneuvers.csv", 2) << std::endl;

    writeSummaryJson("output/test_summary.json", 30, 0, 721, 195, 23, 0.5, 6, 30, 300);
    if (lineOf("output/test_summary.json", 1) == "{" && lineOf("output/test_summary.json", 2) == "  \"objects_loaded\": 30,")
        std::cout << "PASS: summary.json" << std::endl;
    else std::cout << "FAIL: summary.json" << std::endl;

    if (!writeEventsCsv("no_such_folder/x.csv", events)) std::cout << "PASS: writing to a missing folder gives false" << std::endl;
    else std::cout << "FAIL: writing to a missing folder gives false" << std::endl;

    return 0;
}

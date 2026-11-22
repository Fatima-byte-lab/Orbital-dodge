// Owner: Fatima
#include "file_output.h"
#include "risk.h"
#include <fstream>

bool writeObjectsCsv(const std::string& path, const DynamicArray<Object>& objects) {
    std::ofstream out(path.c_str());
    if (!out.is_open()) return false;
    out << "object_id,name,type,protected" << std::endl;
    for (int i = 0; i < objects.size(); i++) {
        out << objects[i].id << "," << objects[i].name << ","
            << objects[i].type << "," << objects[i].isProtected << std::endl;
    }
    return true;
}

bool writePositionsCsv(const std::string& path, const DynamicArray<Sample>& samples) {
    std::ofstream out(path.c_str());
    if (!out.is_open()) return false;
    out << "object_id,t_seconds,x_km,y_km,z_km" << std::endl;
    out.setf(std::ios::fixed);
    out.precision(3);
    for (int i = 0; i < samples.size(); i++) {
        out << samples[i].id << "," << samples[i].t << ","
            << samples[i].pos.x << "," << samples[i].pos.y << ","
            << samples[i].pos.z << std::endl;
    }
    return true;
}

bool writeEventsCsv(const std::string& path, const DynamicArray<Event>& events) {
    std::ofstream out(path.c_str());
    if (!out.is_open()) return false;
    out << "event_id,t_seconds,object_a,object_b,miss_km,risk,level" << std::endl;
    for (int i = 0; i < events.size(); i++) {
        out << events[i].id << "," << events[i].t << "," << events[i].a << ","
            << events[i].b << "," << events[i].miss << "," << events[i].risk << ","
            << levelName(events[i].level) << std::endl;
    }
    return true;
}

bool writeBfsCsv(const std::string& path, int root, const DynamicArray<int>& levels) {
    std::ofstream out(path.c_str());
    if (!out.is_open()) return false;
    out << "root_object,object_id,level" << std::endl;
    for (int i = 0; i < levels.size(); i++) {
        if (levels[i] >= 0) {
            out << root << "," << i << "," << levels[i] << std::endl;
        }
    }
    return true;
}

bool writeManeuversCsv(const std::string& path, const DynamicArray<ManeuverRecord>& list) {
    std::ofstream out(path.c_str());
    if (!out.is_open()) return false;
    out << "event_id,satellite_id,burn_t_seconds,dv_m_s,direction,new_miss_km,status" << std::endl;
    for (int i = 0; i < list.size(); i++) {
        out << list[i].eventId << "," << list[i].satId << "," << list[i].burnT << ","
            << list[i].dv << "," << list[i].direction << "," << list[i].newMiss << ","
            << list[i].status << std::endl;
    }
    return true;
}

bool writeSummaryJson(const std::string& path, int loaded, int skipped, int steps,
                      int candidates, int events, double seconds,
                      double windowHours, double stepSeconds, double cellSizeKm) {
    std::ofstream out(path.c_str());
    if (!out.is_open()) return false;
    out << "{" << std::endl;
    out << "  \"objects_loaded\": " << loaded << "," << std::endl;
    out << "  \"records_skipped\": " << skipped << "," << std::endl;
    out << "  \"time_steps\": " << steps << "," << std::endl;
    out << "  \"candidate_pairs\": " << candidates << "," << std::endl;
    out << "  \"events\": " << events << "," << std::endl;
    out << "  \"run_seconds\": " << seconds << "," << std::endl;
    out << "  \"window_hours\": " << windowHours << "," << std::endl;
    out << "  \"time_step_seconds\": " << stepSeconds << "," << std::endl;
    out << "  \"cell_size_km\": " << cellSizeKm << std::endl;
    out << "}" << std::endl;
    return true;
}

// Owner: Fatima
#include "settings.h"
#include <fstream>

Settings::Settings() {
windowHours = 6;
timeStepSeconds = 30;
cellSizeKm = 300;
missLimitKm = 10;
uncertaintyKm = 1;
redLimit = 0.0001;
yellowLimit = 0.00001;
leadTimeHours = 6;
}

bool Settings::load(const std::string& path) {
std::ifstream file(path.c_str());
if (!file.is_open()) {
return false;
}

std::string key;
std::string equals;
double value;

while (file >> key >> equals >> value) {
    if (key == "window_hours") windowHours = value;
    if (key == "time_step_seconds") timeStepSeconds = value;
    if (key == "cell_size_km") cellSizeKm = value;
    if (key == "miss_limit_km") missLimitKm = value;
    if (key == "uncertainty_km") uncertaintyKm = value;
    if (key == "red_limit") redLimit = value;
    if (key == "yellow_limit") yellowLimit = value;
    if (key == "lead_time_hours") leadTimeHours = value;
}
return true;

}
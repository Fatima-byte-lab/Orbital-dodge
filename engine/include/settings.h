#pragma once
#include <string>

class Settings {
public:
double windowHours;
double timeStepSeconds;
double cellSizeKm;
double missLimitKm;
double uncertaintyKm;
double redLimit;
double yellowLimit;
double leadTimeHours;

Settings();
bool load(const std::string& path);

};
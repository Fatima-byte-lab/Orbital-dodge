#include <iostream>
#include "settings.h"
int main() {
Settings s;

if (s.cellSizeKm == 300) std::cout << "PASS: default cell size" << std::endl;
else std::cout << "FAIL: default cell size" << std::endl;

s.windowHours = 99;
s.cellSizeKm = 1;

if (s.load("data/settings.txt")) std::cout << "PASS: file opened" << std::endl;
else std::cout << "FAIL: f                                                                                  ile opened" << std::endl;

if (s.windowHours == 24) std::cout << "PASS: window_hours" << std::endl;
else std::cout << "FAIL: window_hours" << std::endl;

if (s.timeStepSeconds == 30) std::cout << "PASS: time_step_seconds" << std::endl;
else std::cout << "FAIL: time_step_seconds" << std::endl;

if (s.cellSizeKm == 300) std::cout << "PASS: cell_size_km" << std::endl;
else std::cout << "FAIL: cell_size_km" << std::endl;

if (s.missLimitKm == 10) std::cout << "PASS: miss_limit_km" << std::endl;
else std::cout << "FAIL: miss_limit_km" << std::endl;

if (s.uncertaintyKm == 1) std::cout << "PASS: uncertainty_km" << std::endl;
else std::cout << "FAIL: uncertainty_km" << std::endl;

if (s.redLimit == 0.0001) std::cout << "PASS: red_limit" << std::endl;
else std::cout << "FAIL: red_limit" << std::endl;

if (s.yellowLimit == 0.00001) std::cout << "PASS: yellow_limit" << std::endl;
else std::cout << "FAIL: yellow_limit" << std::endl;

if (s.leadTimeHours == 6) std::cout << "PASS: lead_time_hours" << std::endl;
else std::cout << "FAIL: lead_time_hours" << std::endl;

Settings t;
if (t.load("data/no_such_file.txt") == false) std::cout << "PASS: missing file gives false" << std::endl;
else std::cout << "FAIL: missing file gives false" << std::endl;

if (t.cellSizeKm == 300) std::cout << "PASS: defaults kept when file is missing" << std::endl;
else std::cout << "FAIL: defaults kept when file is missing" << std::endl;

return 0;

}
#include <iostream>
#include <fstream>
#include <string>
#include "logger.h"

int main() {
Logger log;

log.write("this is ignored because the log is not open");
if (log.count() == 0) std::cout << "PASS: write before open does nothing" << std::endl;
else std::cout << "FAIL: write before open does nothing" << std::endl;

if (log.open("output/test_log.txt")) std::cout << "PASS: open works" << std::endl;
else std::cout << "FAIL: open works" << std::endl;

log.write("first message");
log.write("second message");

if (log.count() == 2) std::cout << "PASS: count is 2" << std::endl;
else std::cout << "FAIL: count is 2" << std::endl;

log.close();

std::ifstream in("output/test_log.txt");
std::string line1;
std::string line2;
std::getline(in, line1);
std::getline(in, line2);

if (line1 == "first message") std::cout << "PASS: first line saved" << std::endl;
else std::cout << "FAIL: first line saved" << std::endl;

if (line2 == "second message") std::cout << "PASS: second line saved" << std::endl;
else std::cout << "FAIL: second line saved" << std::endl;

Logger bad;
if (bad.open("no_such_folder/x.txt") == false) std::cout << "PASS: bad folder gives false" << std::endl;
else std::cout << "FAIL: bad folder gives false" << std::endl;

return 0;

}
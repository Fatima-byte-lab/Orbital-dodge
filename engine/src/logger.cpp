// Owner: Fatima
#include "logger.h"

Logger::Logger() {
lines = 0;
}

Logger::~Logger() {
close();
}

bool Logger::open(const std::string& path) {
close();
file.open(path.c_str());
lines = 0;
return file.is_open();
}

void Logger::write(const std::string& message) {
if (!file.is_open()) {
return;
}
file << message << std::endl;
lines++;
}

int Logger::count() const {
return lines;
}

void Logger::close() {
if (file.is_open()) {
file.close();
}}
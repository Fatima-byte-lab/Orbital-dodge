// Owner: Fatima
#pragma once
#include <string>
#include <fstream>

class Logger {
private:
std::ofstream file;
int lines;
Logger(const Logger&) = delete;
Logger& operator=(const Logger&) = delete;

public:
Logger();
~Logger();
bool open(const std::string& path);
void write(const std::string& message);
int count() const;
void close();
};
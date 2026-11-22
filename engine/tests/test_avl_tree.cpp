// Owner: Fatima
#include "tle_loader.h"
#include <fstream>
#include <cstdlib>
#include <cctype>
#include <sstream>

// Removes spaces and the \r character from the end of a line.
static std::string cutEnd(const std::string& s) {
    std::string r = s;
    while (r.size() > 0 && (r[r.size() - 1] == ' ' || r[r.size() - 1] == '\r' || r[r.size() - 1] == '\n')) {
        r = r.substr(0, r.size() - 1);
    }
    return r;
}

static std::string makeUpper(const std::string& s) {
    std::string r = s;
    for (size_t i = 0; i < r.size(); i++) {
        r[i] = (char)std::toupper((unsigned char)r[i]);
    }
    return r;
}

// Reads the columns from first to last (counting from 1, like the TLE description).
static double numberAt(const std::string& line, int first, int last) {
    std::string part = line.substr(first - 1, last - first + 1);
    return std::atof(part.c_str());
}

bool checksumOk(const std::string& line) {
    if (line.size() < 69) {
        return false;
    }
    int sum = 0;
    for (int i = 0; i < 68; i++) {
        char c = line[i];
        if (c >= '0' && c <= '9') {
            sum = sum + (c - '0');
        } else if (c == '-') {
            sum = sum + 1;
        }
    }
    int expected = line[68] - '0';
    return (sum % 10) == expected;
}

bool isValidRecord(const std::string& line1, const std::string& line2, std::string& reason) {
    if (line1.size() != 69) {
        reason = "line 1 does not have 69 characters";
        return false;
    }
    if (line2.size() != 69) {
        reason = "line 2 does not have 69 characters";
        return false;
    }
    if (line1[0] != '1' || line1[1] != ' ') {
        reason = "line 1 does not start with 1";
        return false;
    }
    if (line2[0] != '2' || line2[1] != ' ') {
        reason = "line 2 does not start with 2";
        return false;
    }
    if (line1.substr(2, 5) != line2.substr(2, 5)) {
        reason = "catalog numbers are different on the two lines";
        return false;
    }
    if (!checksumOk(line1)) {
        reason = "line 1 check digit is wrong";
        return false;
    }
    if (!checksumOk(line2)) {
        reason = "line 2 check digit is wrong";
        return false;
    }
    // The eccentricity (columns 27 to 33) must be 7 digits.
    for (int i = 26; i < 33; i++) {
        if (line2[i] < '0' || line2[i] > '9') {
            reason = "eccentricity cannot be read";
            return false;
        }
    }
    double motion = numberAt(line2, 53, 63);
    if (motion <= 0) {
        reason = "mean motion cannot be read";
        return false;
    }
    double inclination = numberAt(line2, 9, 16);
    if (inclination < 0 || inclination > 180) {
        reason = "inclination is out of range";
        return false;
    }
    return true;
}

int markProtected(const std::string& name) {
    std::string up = makeUpper(name);
    if (up.find("PAKSAT") != std::string::npos) return 1;
    if (up.find("PRSS") != std::string::npos) return 1;
    if (up.find("PAKTES") != std::string::npos) return 1;
    if (up.find("PRSC") != std::string::npos) return 1;
    return 0;
}

std::string guessType(const std::string& name) {
    std::string up = makeUpper(name);
    if (up.find("DEB") != std::string::npos) return "DEBRIS";
    if (up.find("R/B") != std::string::npos) return "ROCKET_BODY";
    return "PAYLOAD";
}

int loadCatalog(const std::string& path, DynamicArray<Object>& objects,
                Logger& log, int& skipped) {
    skipped = 0;
    std::ifstream file(path.c_str());
    if (!file.is_open()) {
        log.write("Cannot open catalog file: " + path);
        return 0;
    }

    int loaded = 0;
    int lineNumber = 0;
    std::string line;
    std::string lastName = "";

    while (std::getline(file, line)) {
        lineNumber++;
        line = cutEnd(line);
        if (line.size() == 0) {
            continue;
        }

        if (line.size() >= 2 && line[0] == '1' && line[1] == ' ') {
            // This is line 1 of a record. Line 2 must come next.
            int recordLine = lineNumber;
            std::string line1 = line;
            std::string line2;
            if (!std::getline(file, line2)) {
                std::ostringstream lonely;
                lonely << "Line " << recordLine << " (" << lastName << "): record has no line 2";
                log.write(lonely.str());
                skipped++;
                break;
            }
            lineNumber++;
            line2 = cutEnd(line2);

            std::string reason;
            if (isValidRecord(line1, line2, reason)) {
                Object o;
                o.id = objects.size() + 1;
                o.name = lastName;
                if (o.name.size() >= 2 && o.name[0] == '0' && o.name[1] == ' ') {
                    o.name = o.name.substr(2);
                }
                if (o.name.size() == 0) {
                    o.name = "UNKNOWN";
                }
                o.type = guessType(o.name);
                o.isProtected = markProtected(o.name);
                o.line1 = line1;
                o.line2 = line2;
                o.inclination = numberAt(line2, 9, 16);
                o.raan = numberAt(line2, 18, 25);
                o.eccentricity = std::atof(("0." + line2.substr(26, 7)).c_str());
                o.argPerigee = numberAt(line2, 35, 42);
                o.meanAnomaly = numberAt(line2, 44, 51);
                o.meanMotion = numberAt(line2, 53, 63);
                objects.pushBack(o);
                loaded++;
            } else {
                std::ostringstream message;
                message << "Line " << recordLine << " (" << lastName << "): " << reason;
                log.write(message.str());
                skipped++;
            }
            lastName = "";
        } else if (line.size() >= 2 && line[0] == '2' && line[1] == ' ') {
            // A lonely line 2: ignore it.
        } else {
            lastName = line;
        }
    }
    return loaded;
}

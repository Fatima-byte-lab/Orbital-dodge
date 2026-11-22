// Owner: Fatima
// Reads a catalog file in TLE format (name line, line 1, line 2 for each object).
#pragma once
#include <string>
#include "types.h"
#include "dynamic_array.h"
#include "logger.h"

// Reads the file. Good records go into 'objects'. Bad records are written to the
// log and skipped. Gives back the number of good records.
int loadCatalog(const std::string& path, DynamicArray<Object>& objects,
                Logger& log, int& skipped);

// Checks one record. If it is bad, 'reason' tells why.
bool isValidRecord(const std::string& line1, const std::string& line2, std::string& reason);

// The check digit at the end of a TLE line (digits add up, a minus sign counts as 1).
bool checksumOk(const std::string& line);

// 1 if the name contains PAKSAT, PRSS, PAKTES or PRSC, otherwise 0.
int markProtected(const std::string& name);

// PAYLOAD, DEBRIS or ROCKET_BODY, guessed from the name.
std::string guessType(const std::string& name);

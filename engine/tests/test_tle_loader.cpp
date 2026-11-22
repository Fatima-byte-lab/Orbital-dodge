#include <iostream>
#include <fstream>
#include "tle_loader.h"

int main() {
    std::string l1a = "1 90001U 26001A   26322.50000000  .00000000  00000-0  00000-0 0  9999";
    std::string l2a = "2 90001  51.6000  40.0000 0001000   0.0000 193.3333 15.20000000123457";
    std::string l1b = "1 90002U 26001A   26322.50000000  .00000000  00000-0  00000-0 0  9990";
    std::string l2b = "2 90002  98.2000  40.0000 0001000   0.0000 193.3424 15.20000000123456";

    // The checksum tests
    if (checksumOk(l1a) && checksumOk(l2a)) std::cout << "PASS: good lines pass the check digit" << std::endl;
    else std::cout << "FAIL: good lines pass the check digit" << std::endl;
    if (!checksumOk(l1a.substr(0, 68) + "0")) std::cout << "PASS: wrong check digit is found" << std::endl;
    else std::cout << "FAIL: wrong check digit is found" << std::endl;

    // Names
    if (markProtected("PAKSAT-1R") == 1 && markProtected("prss-1") == 1 && markProtected("PAKTES-1A") == 1 && markProtected("PRSC-EO1") == 1)
        std::cout << "PASS: Pakistani satellites are protected" << std::endl;
    else std::cout << "FAIL: Pakistani satellites are protected" << std::endl;
    if (markProtected("STARLINK-1234") == 0) std::cout << "PASS: other satellites are not protected" << std::endl;
    else std::cout << "FAIL: other satellites are not protected" << std::endl;
    if (guessType("COSMOS 2251 DEB") == "DEBRIS" && guessType("SL-8 R/B") == "ROCKET_BODY" && guessType("ISS (ZARYA)") == "PAYLOAD")
        std::cout << "PASS: type is guessed from the name" << std::endl;
    else std::cout << "FAIL: type is guessed from the name" << std::endl;

    // A catalog file with 2 good records and 2 damaged records.
    {
        std::ofstream f("output/test_catalog.txt");
        f << "PAKSAT-DEMO\r\n" << l1a << "\r\n" << l2a << "\r\n";                   // good (with Windows line ends)
        f << "BROKEN LENGTH\n" << l1a.substr(0, 60) << "\n" << l2a << "\n";          // line 1 is too short
        f << "COSMOS 2251 DEB\n" << l1b << "\n" << l2b << "\n";                      // good
        f << "BAD CHECKSUM\n" << l1b.substr(0, 68) << "5\n" << l2b << "\n";           // wrong check digit
    }

    DynamicArray<Object> objects;
    Logger log;
    log.open("output/test_loader_log.txt");
    int skipped = 0;
    int loaded = loadCatalog("output/test_catalog.txt", objects, log, skipped);

    if (loaded == 2 && objects.size() == 2) std::cout << "PASS: 2 good records loaded" << std::endl;
    else std::cout << "FAIL: 2 good records loaded: " << loaded << std::endl;
    if (skipped == 2) std::cout << "PASS: 2 damaged records skipped" << std::endl;
    else std::cout << "FAIL: 2 damaged records skipped: " << skipped << std::endl;
    if (log.count() == 2) std::cout << "PASS: the log names both bad records" << std::endl;
    else std::cout << "FAIL: the log names both bad records: " << log.count() << std::endl;

    if (objects[0].id == 1 && objects[1].id == 2) std::cout << "PASS: ids are 1 and 2" << std::endl;
    else std::cout << "FAIL: ids are 1 and 2" << std::endl;
    if (objects[0].name == "PAKSAT-DEMO" && objects[1].name == "COSMOS 2251 DEB") std::cout << "PASS: names are read (Windows line ends are removed)" << std::endl;
    else std::cout << "FAIL: names are read: [" << objects[0].name << "]" << std::endl;
    if (objects[0].isProtected == 1 && objects[1].isProtected == 0) std::cout << "PASS: protected flag" << std::endl;
    else std::cout << "FAIL: protected flag" << std::endl;
    if (objects[1].type == "DEBRIS") std::cout << "PASS: debris type" << std::endl;
    else std::cout << "FAIL: debris type" << std::endl;
    if (objects[0].inclination == 51.6 && objects[0].raan == 40.0 && objects[0].meanMotion == 15.2)
        std::cout << "PASS: inclination, raan and mean motion are read" << std::endl;
    else std::cout << "FAIL: inclination, raan and mean motion are read" << std::endl;
    if (objects[0].eccentricity > 0.00009 && objects[0].eccentricity < 0.00011 && objects[0].meanAnomaly > 193.33 && objects[0].meanAnomaly < 193.34)
        std::cout << "PASS: eccentricity and mean anomaly are read" << std::endl;
    else std::cout << "FAIL: eccentricity and mean anomaly are read" << std::endl;

    // A file that does not exist.
    DynamicArray<Object> none;
    Logger log2;
    int skipped2 = 0;
    if (loadCatalog("data/no_such_file.txt", none, log2, skipped2) == 0 && none.size() == 0)
        std::cout << "PASS: missing file gives 0 objects" << std::endl;
    else std::cout << "FAIL: missing file gives 0 objects" << std::endl;

    return 0;
}

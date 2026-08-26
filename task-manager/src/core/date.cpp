#include "../../include/date.h"

#include <ctime>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
std::time_t Date::getCurrentDate() { return std::time(nullptr); }

// parses "yy-mm-dd" string and returns time_t
// const to not be able to modify, passes by reference & so we don't create new
// locale variable and save mem
std::time_t Date::getFutureDate(const std::string& date_string) {
    if (date_string.size() != 10 || date_string[4] != '-' ||
        date_string[7] != '-') {
        throw std::invalid_argument("Date must be in yy-mm-dd format");
    }

    int y, m, d;
    try {
        y = std::stoi(date_string.substr(0, 4));
        m = std::stoi(date_string.substr(5, 2));
        d = std::stoi(date_string.substr(8, 2));
    } catch (...) {
        throw std::invalid_argument("Invalid numeric values in date");
    }

    if (m < 1 || m > 12 || d < 1 || d > 31) {
        throw std::invalid_argument("Month or day out of range");
    }

    struct std::tm tmDate;
    // -1900 because tm_year starts counting from 1900
    tmDate.tm_year = y - 1900;
    tmDate.tm_mon = m - 1;
    tmDate.tm_mday = d;
    tmDate.tm_hour = 0;
    tmDate.tm_min = 0;
    tmDate.tm_sec = 0;

    std::time_t futureTime = std::mktime(&tmDate);
    if (futureTime <= std::time(nullptr)) {
        throw std::invalid_argument("Date must be in the future");
    }

    return futureTime;
}

std::string Date::readableDate(const std::time_t& time) {
    // breaks time_t time into tm struct
    std::tm* tmPtr = std::localtime(&time);
    // output string stream
    std::ostringstream oss;
    oss << std::put_time(tmPtr, "%Y-%m-%d %H:%M%S");
    return oss.str();
}

#include "../../include/date.h"

#include <ctime>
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

    std::time_t idk = time(nullptr);
    return idk;
}

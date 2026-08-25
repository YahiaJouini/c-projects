#include <string>
#ifndef DATE_H

#include <ctime>

class Date {
   public:
    static std::time_t getCurrentDate();
    static std::time_t getFutureDate(const std::string& time_string);
};

#endif

#include <string>
#ifndef DATE_H

#include <ctime>

class Date {
   public:
    static std::time_t getCurrentDate();
    static std::time_t getFutureDate(const std::string&);
    static std::string readableDate(const std::time_t&);
};

#endif

#ifndef DATE_H

#include <ctime>

class Date {
   public:
    static std::time_t getCurrentDate();
    static std::time_t getFutureDate();
};

#endif

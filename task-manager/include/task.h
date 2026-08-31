#ifndef TASK_H
#define TASK_H

#include <ctime>
#include <string>
#include <vector>

#include "date.h"

class Task {
   private:
    std::string task;
    bool completed;
    time_t date;
    time_t created_at;

   public:
    Task();
    void setDate(const std::string);
    void setTask(const std::string);
    void setCompleted(const bool);
    void readValues();
    std::string toString();
};

#endif

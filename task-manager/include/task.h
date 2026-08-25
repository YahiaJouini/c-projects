#ifndef TASK_H
#define TASK_H

#include <string>

#include "date.h"

class Task {
   private:
    std::string task;
    bool completed;
    Date date;

   public:
    Task();
    void setDate(Date d);
    void setTask(std::string task);
    void seCompleted(bool completed);
    void readValues();
    std::string toString();
};

#endif

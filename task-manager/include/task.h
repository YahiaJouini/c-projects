#ifndef TASK_H
#define TASK_H

#include <string>

class Task {
   private:
    int due_date;
    int createdAt;
    std::string task;
    bool completed;

   public:
    Task(int due_date, int createdAt, std::string task, bool completed);
    std::string toString();
};

#endif

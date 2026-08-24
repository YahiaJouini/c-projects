#include "task.h"

Task::Task(int due_date, int createdAt, std::string task, bool completed)
    : due_date(due_date),
      createdAt(createdAt),
      task(task),
      completed(completed) {};

std::string Task::toString() { return "Task : " + task; }

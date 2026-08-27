#include "../../include/task.h"

#include <iostream>
#include <stdexcept>
#include <string>

Task::Task()
    : task(""), completed(false), date(0), created_at(std::time(nullptr)) {}

void Task::setTask(const std::string task) { this->task = task; }

void Task::setDate(const std::string date_string) {
    this->date = Date::getFutureDate(date_string);
}

void Task::setCompleted(const bool completed) { this->completed = completed; }

std::string Task::toString() {
    return "Task : " + this->task +
           " CreatedAt : " + Date::readableDate(this->date) + " Due date " +
           Date::readableDate(this->date);
}

void Task::readValues() {
    std::string task;
    std::string due_date;

    std::cout << "Please Enter a task : " << std::endl;
    std::getline(std::cin, task);
    setTask(task);

    while (true) {
        std::cout << "Please Enter a due date : " << std::endl;
        std::getline(std::cin, due_date);
        try {
            this->setDate(due_date);
            break;
        } catch (const std::invalid_argument& err) {
            std::cout << err.what() << std::endl;
        }
    }
    this->setCompleted(false);
    std::cout << "Task created successfully" << std::endl;
}

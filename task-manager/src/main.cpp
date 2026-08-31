#include <cctype>
#include <exception>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <vector>

#include "../include/task.h"

void selectIndex(size_t& selected_index, size_t tasks_size) {
    std::cout << "Select a task : ";
    if (!(std::cin >> selected_index)) {
        std::cin.clear();  // clear error flags
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(),
                        '\n');  // discard bad input
        throw std::runtime_error("Invalid input! Please enter a number.");
    }
    if (selected_index >= tasks_size) {
        throw std::runtime_error("You don't have a task with that index!");
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int main() {
    char action;
    std::vector<Task> tasks;
    // the selected element index to delete or update
    size_t selected_index;
    while (true) {
        // show a table of tasks
        if (tasks.size() > 0) {
            std::cout << "******************************" << std::endl;
            for (size_t i = 0; i < tasks.size(); i++) {
                std::cout << tasks[i].toString() << std::endl;
            }
            std::cout << "******************************" << std::endl;
        }
        std::cout << "I (insert), U (update), D (delete)" << std::endl;
        std::cin >> action;
        // clears input buffer from any white spaces
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        switch (std::toupper(action)) {
            case 'I': {
                Task task;
                task.readValues();
                tasks.push_back(task);
                break;
            }
            case 'U':
                try {
                    selectIndex(selected_index, tasks.size());
                    tasks[selected_index].readValues();
                } catch (const std::exception& e) {
                    std::cout << e.what() << std::endl;
                }
                break;
            case 'D':
                selectIndex(selected_index, tasks.size());
                tasks.erase(tasks.begin() + selected_index);
                break;
            default:
                std::cout << "Invalid action\n";
        }
    }
    return 0;
}

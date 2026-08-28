#include <iostream>
#include <limits>
#include <vector>

#include "../include/task.h"

int main() {
    char action;
    std::vector<Task> tasks;
    ulong i;
    while (true) {
        // show a table of tasks
        if (tasks.size() > 0) {
            std::cout << "******************************" << std::endl;
            for (i = 0; i < tasks.size(); i++) {
                std::cout << tasks[i].toString() << std::endl;
            }
            std::cout << "******************************" << std::endl;
        }
        std::cout << "I (insert), U (update), D (delete), S (show)"
                  << std::endl;
        std::cin >> action;
        // clears input buffer from any white spaces
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        switch (action) {
            case 'I': {
                Task task;
                task.readValues();
                tasks.push_back(task);
                break;
            }
            case 'U':
                // update code
                break;
            case 'D':
                // delete code
                break;
            default:
                std::cout << "Invalid action\n";
        }
    }
    return 0;
}

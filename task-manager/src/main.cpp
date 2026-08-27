#include <iostream>
#include <limits>

#include "../include/task.h"

int main() {
    char action;
    while (true) {
        std::cout << "I (insert), U (update), D (delete), S (show)"
                  << std::endl;
        std::cin >> action;
        // clears input buffer
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        switch (action) {
            case 'I': {
                Task task;
                task.readValues();
                break;
            }

            case 'U':
                // update code
                break;
            case 'D':
                // delete code
                break;
            case 'S':
                // show code
                break;
            default:
                std::cout << "Invalid action\n";
        }
    }
    return 0;
}

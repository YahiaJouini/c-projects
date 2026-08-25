#include <iostream>

#include "../include/task.h"

int main() {
    char action;
    while (true) {
        std::cout << "I (insert), U (update), D (delete), S (show)"
                  << std::endl;
        std::cin >> action;
        switch (action) {
            case 'I':

                break;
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
        return 0;
    }
}

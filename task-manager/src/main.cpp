#include <iostream>
#include <stdexcept>
#include <string>

#include "../include/date.h"

int main() {
    char action;
    while (true) {
        std::cout << "I (insert), U (update), D (delete), S (show)"
                  << std::endl;
        std::cin >> action;
        switch (action) {
            case 'I': {
                try {
                    std::string date_string = "24-12-20";
                    std::cout << Date::getFutureDate(date_string) << std::endl;
                } catch (const std::invalid_argument& e) {
                    std::cerr << e.what() << std::endl;
                }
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

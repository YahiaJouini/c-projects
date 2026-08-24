#include <iostream>

#include "task.h"
int main() {
    Task task(13, 13, "this is a task", true);
    std::cout << task.toString();
    return 0;
}

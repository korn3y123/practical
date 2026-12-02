#include "../include/Menu.h"

#include <iostream>
#include <stdexcept>

int main() {
    try {
        Bank bank("Credit Bank", 1000000);
        Menu menu(bank);
        menu.run();
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << std::endl;
        return 1;
    }

    return 0;
}

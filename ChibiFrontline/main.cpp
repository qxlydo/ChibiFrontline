
#include "Application.h"
#include "Player.h"

#include <iostream>

int main(int argc, char* argv[]) {
    try {
        lydo::Application app;

        app.addObject<lydo::Player>();

        app.run();
    }
    catch (const std::exception& e) {
        std::cerr << "Application error: "
            << e.what() << '\n';

        return 1;
    }

    return 0;
}

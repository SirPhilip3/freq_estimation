#include <iostream>

#include "TUI.hpp"
#include "SketchManager.hpp"

int main() {
    SketchManager manager(0.1, 0.01);
    TUI tui(manager);
    tui.run();

    return 0;
}   
#include <iostream>

#include "TUI.hpp"
#include "SketchManager.hpp"
#include "StreamService.hpp"

int main() {
    printf("Insert the epsilon and delta values (e.g., 'epsilon 0.01' and 'delta 0.05') before selecting a sketch.\n");

    float epsilon, delta;

    printf("epsilon: ");
    std::cin >> epsilon;

    printf("delta: ");
    std::cin >> delta;

    SketchManager manager(epsilon, delta, true);

    StreamService streamService(manager);

    TUI tui(manager, streamService);
    tui.run();

    return 0;
}   
#include <iostream>

#include "TUI.hpp"
#include "SketchManager.hpp"
#include "StreamService.hpp"

int main() {
    printf("Insert the epsilon and delta values (e.g., 'epsilon 0.01' and 'delta 0.01') before selecting a sketch.\n");

    float epsilon, delta;

    printf("epsilon: ");
    std::cin >> epsilon;

    printf("delta: ");
    std::cin >> delta;

    printf("do you want to enable validation? (y/n): ");
    char validation_choice;
    std::cin >> validation_choice;
    bool validation_enabled = (validation_choice == 'y' || validation_choice == 'Y');

    SketchManager manager(epsilon, delta, validation_enabled);

    StreamService streamService(manager);

    TUI tui(manager, streamService);
    tui.run();

    return 0;
}   
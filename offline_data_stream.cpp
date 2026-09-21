#include <iostream>

#include "TUI.hpp"
#include "SketchManager.hpp"
#include "OfflineStreamService.hpp"
#include <chrono>

int main() {

    float epsilon = 0.0001, delta = 0.0001; //! standard values for offline mode

    SketchManager manager(epsilon, delta, true);
    manager.enableMisraGries();
    manager.enableCountMin();
    manager.enableCountSketch();

    OfflineStreamService dataStream(manager, false);
    printf("Streaming data from stdin...\n");
    auto start = std::chrono::high_resolution_clock::now();
    dataStream.run(std::cin);
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = end - start;
    std::cout << "Elapsed time: " << elapsed.count() << " seconds" << std::endl;
    
    if (std::freopen("/dev/tty", "r", stdin) == nullptr) {
        std::cerr << "Could not reopen terminal input\n";
        return 1;
    }
    
    std::cin.clear();

    TUI tui(manager);
    tui.run();

    return 0;
}   
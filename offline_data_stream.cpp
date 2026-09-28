#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

#include "TUI.hpp"
#include "SketchManager.hpp"
#include "OfflineStreamService.hpp"
#include <chrono>

int main() {

    float epsilon = 0.0001f;
    float delta = 0.0001f;
    bool validation_enabled = true;  //! fallbacks
    std::vector<std::string> enabled_sketches;

    // setup txt formate : 
    // first line: epsilon
    // second line: delta
    // third line: validation_enabled (1 or 0)
    // fourth line: sketches to enable (ms,cm,cmu,cs) separated by , no spaces
    // todo fifth line: input stream (stdin or file path) NOT IMPLEMENTED YET MAYBE TO IMPLEMENT LATER

    std::ifstream config_file("offline_data_sketch_setup.txt");

    if (config_file.is_open()) {
        std::string line;
        std::getline(config_file, line);
        epsilon = std::stof(line);
        printf("Epsilon set to: %f\n", epsilon);

        std::getline(config_file, line);
        delta = std::stof(line);
        printf("Delta set to: %f\n", delta);

        std::getline(config_file, line);
        if (line == "1"){
            validation_enabled = true;
            printf("Validation enabled.\n");
        } else if (line == "0") {
            validation_enabled = false;
            printf("Validation disabled.\n");
        } else {
            std::cerr << "Invalid value for validation_enabled in config file. Using default (true)." << std::endl;
        }

        std::getline(config_file, line);
        std::istringstream sketch_stream(line);
        std::string sketch_id;
        while (std::getline(sketch_stream, sketch_id, ',')) {
            enabled_sketches.push_back(sketch_id);
            printf("Enabled sketch: %s\n", sketch_id.c_str());
        }
    } else {
        std::cerr << "Could not open configuration file. Using default settings.\n";
    }

    SketchManager manager(epsilon, delta, validation_enabled);
    for (const auto& sketch_id : enabled_sketches) {
        if (sketch_id == "ms") {
            manager.enableMisraGries();
        } else if (sketch_id == "cm") {
            manager.enableCountMin();
        } else if (sketch_id == "cmu") {
            manager.enableCountMinCU();
        } else if (sketch_id == "cs") {
            manager.enableCountSketch();
        } else {
            std::cerr << "Unknown sketch ID in config: " << sketch_id << '\n';
        }
    }

    OfflineStreamService dataStream(manager, false); // false indicates that we are not reading from a file, but from stdin
    printf("Streaming data from stdin...\n");
    auto start = std::chrono::high_resolution_clock::now();
    //! maybe do it threaded to avoid blocking the TUI, but for now it's fine
    dataStream.run(std::cin);
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = end - start;
    std::cout << "Elapsed time: " << elapsed.count() << " seconds" << std::endl;
    
    if (std::freopen("/dev/tty", "r", stdin) == nullptr) {
        std::cerr << "Could not reopen terminal input\n";
        std::cin.clear();
        std::fflush(stdout);
        return 1;
    }
    
    std::cin.clear();

    TUI tui(manager);
    tui.run();

    std::fflush(stdout);

    return 0;
}   
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
// #include <functional>

#include "HelpText.hpp"
#include "HelpTextOffline.hpp"
#include "SketchManager.hpp"
#include "StreamService.hpp"
#include "TUI.hpp"

#include <cstdint>

TUI::~TUI(){ //! only in offline to cleanup the manually created fake service since i need the reference for it to be instantiated even if not used for the compiler
    if(isOfflineMode) {
        delete &streamService;
    }
}

TUI::TUI(SketchManager& manager) : sketchManager(manager), streamService(*(new StreamService(manager))), isOfflineMode(true) { // Create a dummy StreamService for offline mode
    // this->streamService = *(new StreamService(manager)); //! Create a dummy StreamService for offline mode NOT USED
    commandHandlers = {
        {"help", [](std::istringstream& args) {
            std::cout << HELP_TEXT_OFFLINE;
        }},
        {"exit", [this](std::istringstream& args) {
            std::cout << "Exiting the program." << std::endl;
            this->running = false;
            return;
        }},
        {"quit", [this](std::istringstream& args) {
            std::cout << "Exiting the program." << std::endl;
            this->running = false;
            return;
        }},
        {"estimate", [this](std::istringstream& args) {
            // Handle the estimate command
            std::uint64_t element;
            if (args >> element) {
                std::cout << "Estimating frequency of element: " << element << std::endl;
                sketchManager.estimate(element);
            } else {
                std::cout << "Invalid element for estimation." << std::endl;
            }
        }},
        {"print", [this](std::istringstream& args) {
            // Handle the print command
            std::cout << "Current state of sketches:" << std::endl;
            sketchManager.printState();
        }},
       {"validate", [this](std::istringstream& args) {

            if (sketchManager.validation_enabled == false) {
                std::cout << "Validation is not enabled. Please enable validation to use this command." << std::endl;
                return;
            }
            // Handle the validate command
            std::uint64_t element;
            if (args >> element) {
                std::cout << "Validating frequency of element: " << element << std::endl;
                auto results = sketchManager.validate(element);
                for (const auto& result : results) {
                    std::cout << "Element: " << result.element
                              << "sketch name: " << result.sketch_name
                              << ", Exact Count: " << result.exact_count
                              << ", Sketch Estimate: " << result.sketch_estimate
                              << ", Error: " << result.error << std::endl;
                }
            } else {
                std::cout << "Invalid element for validation." << std::endl;
            }
        }},
    // Add more command handlers here
    };
}

TUI::TUI(SketchManager& manager, StreamService& service) : sketchManager(manager), streamService(service), isOfflineMode(false) {
    commandHandlers = {
        {"help", [](std::istringstream& args) {
            std::cout << HELP_TEXT;
        }},
        {"exit", [this](std::istringstream& args) {
            std::cout << "Exiting the program." << std::endl;
            this->running = false;
        }},
        {"quit", [this](std::istringstream& args) {
            std::cout << "Exiting the program." << std::endl;
            this->running = false;
        }},
        {"start", [this](std::istringstream& args) {
            int seconds;
            if (args >> seconds) {
                std::cout << "Starting the program for " << seconds << " seconds." << std::endl;
            } else {
                std::cout << "Starting the program indefinitely." << std::endl;
                streamService.start();
            }
        }},
        {"stop", [this](std::istringstream& args) {

            std::cout << "Stopping the input stream." << std::endl;
            streamService.stop();
        }},
        {"sketch", [this](std::istringstream& args) {
            
            std::string sketchId;
            while (args >> sketchId) {
                std::cout << "Selecting sketch: " << sketchId << std::endl;

                if (sketchId == "ms") {
                    sketchManager.enableMisraGries();
                } else if (sketchId == "cm") {
                    sketchManager.enableCountMin();
                } else if (sketchId == "cmu") {
                    sketchManager.enableCountMinCU();
                } else if (sketchId == "cs") {
                    sketchManager.enableCountSketch();
                } else {
                    std::cout << "Unknown sketch ID: " << sketchId << '\n';
                }
            }
        }},
        {"estimate", [this](std::istringstream& args) {
            // Handle the estimate command
            std::uint64_t element;
            if (args >> element) {
                std::cout << "Estimating frequency of element: " << element << std::endl;
                sketchManager.estimate(element);
            } else {
                std::cout << "Invalid element for estimation." << std::endl;
            }
        }},
        {"status", [this](std::istringstream& args) {
            // Handle the status command
            bool isRunning = streamService.status();
            std::cout << "Stream status: " << (isRunning ? "Running" : "Stopped") << std::endl;
        }},
        {"print", [this](std::istringstream& args) {
            // Handle the print command
            std::cout << "Current state of sketches:" << std::endl;
            sketchManager.printState();
        }},
        {"stats", [this](std::istringstream& args) {
            // Handle the stats command
            std::cout << "Current statistics:" << std::endl;
            streamService.get_stats().printStats(); 
        }},
        {"validate", [this](std::istringstream& args) {
            // Handle the validate command

            if (sketchManager.validation_enabled == false) {
                std::cout << "Validation is not enabled. Please enable validation to use this command." << std::endl;
                return;
            }

            std::uint64_t element;
            if (args >> element) {
                std::cout << "Validating frequency of element: " << element << std::endl;
                auto results = sketchManager.validate(element);
                for (const auto& result : results) {
                    std::cout << "Element: " << result.element
                              << "sketch name: " << result.sketch_name
                              << ", Exact Count: " << result.exact_count
                              << ", Sketch Estimate: " << result.sketch_estimate
                              << ", Error: " << result.error << std::endl;
                }
            } else {
                std::cout << "Invalid element for validation." << std::endl;
            }
        }},
    // Add more command handlers here
    };
}

void TUI::run() {
    printf("Enter command (type 'help' for available commands): \n");

    std::string line;
    
    while (this->running && printf("> ") && std::getline(std::cin, line))
    {
        std::istringstream input(line);

        std::string command;
        input >> command;

        auto handler = commandHandlers.find(command);

        if (handler != commandHandlers.end()) {
            handler->second(input);
        } else {
            std::cout << "Unknown command\n";
        }
    }
}
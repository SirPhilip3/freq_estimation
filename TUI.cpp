#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
// #include <functional>

#include "HelpText.hpp"
#include "SketchManager.hpp"
#include "TUI.hpp"


// class TUI {
// private:
//     SketchManager& sketchManager; // reference allo sketch manager usato
//     std::unordered_map<std::string, CommandHandler> commandHandlers; // map of command handlers
//     // int selectedSketch;
//     // float epsilon;
//     // float delta;
// public:
//     TUI(SketchManager& manager);
//     void run();
//     // void handleInput(int choice);
// };

TUI::TUI(SketchManager& manager) : sketchManager(manager) {
    commandHandlers = {
        {"help", [](std::istringstream& args) {
            std::cout << HELP_TEXT;
        }},
        {"exit", [](std::istringstream& args) {
            std::cout << "Exiting the program." << std::endl;
            exit(0);
        }},
        {"quit", [](std::istringstream& args) {
            std::cout << "Exiting the program." << std::endl;
            exit(0);
        }},
        {"start", [](std::istringstream& args) {

            int seconds;
            if (args >> seconds) {
                std::cout << "Starting the program for " << seconds << " seconds." << std::endl;
                // Start processing input from Blitzortung for the specified time
            } else {
                std::cout << "Starting the program indefinitely." << std::endl;
                // Start processing input from Blitzortung indefinitely
            }
        }},
        {"stop", [](std::istringstream& args) {

            std::cout << "Stopping the input stream." << std::endl;
            // Stop processing input from Blitzortung
        }},
        {"sketch", [this](std::istringstream& args) {
            
            std::string sketchId;
            while (args >> sketchId) {
                std::cout << "Selecting sketch: " << sketchId << std::endl;

                if (sketchId == "ms") {
                    sketchManager.enableMisraGries();
                } else if (sketchId == "cm") {
                    sketchManager.enableCountMin();
                } else if (sketchId == "cs") {
                    sketchManager.enableCountSketch();
                } else {
                    std::cout << "Unknown sketch ID: " << sketchId << '\n';
                }
            }
        }},
        {"epsilon", [](std::istringstream& args) {
            // Handle the epsilon command
            float value;
            if (args >> value) {
                std::cout << "Setting epsilon to: " << value << std::endl;
                // Set the error parameter
            } else {
                std::cout << "Invalid epsilon value." << std::endl;
            }
        }},
        {"delta", [](std::istringstream& args) {
            // Handle the delta command
            float value;
            if (args >> value) {
                std::cout << "Setting delta to: " << value << std::endl;
                // Set the confidence parameter
            } else {
                std::cout << "Invalid delta value." << std::endl;
            }
        }},
        {"estimate", [](std::istringstream& args) {
            // Handle the estimate command
            int element;
            if (args >> element) {
                std::cout << "Estimating frequency of element: " << element << std::endl;
                // Estimate the frequency of the specified element
            } else {
                std::cout << "Invalid element for estimation." << std::endl;
            }
        }}
    // Add more command handlers here
    };
}


void TUI::run() {
    printf("Enter command (type 'help' for available commands): \n");

    std::string line;
    while (printf("> ") && std::getline(std::cin, line))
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
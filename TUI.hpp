#ifndef TUI_HPP
#define TUI_HPP

#include <unordered_map>
#include <functional>
#include <sstream>
#include <string>

#include "SketchManager.hpp"

using CommandHandler = std::function<void(std::istringstream&)>;

class TUI {
private:
    SketchManager& sketchManager; // reference allo sketch manager usato
    std::unordered_map<std::string, CommandHandler> commandHandlers; // map of command handlers
    // int selectedSketch;
    // float epsilon;
    // float delta;
public:
    TUI(SketchManager& manager);
    void run();
    // void handleInput(int choice);
};
#endif // TUI_HPP
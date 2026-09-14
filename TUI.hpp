#ifndef TUI_HPP
#define TUI_HPP

#include <unordered_map>
#include <functional>
#include <sstream>
#include <string>

#include "SketchManager.hpp"
#include "StreamService.hpp"

using CommandHandler = std::function<void(std::istringstream&)>;

class TUI {
private:
    SketchManager& sketchManager; // reference allo sketch manager usato
    std::unordered_map<std::string, CommandHandler> commandHandlers; // map of command handlers

    StreamService& streamService; // reference to the StreamService
    // int selectedSketch;
    // float epsilon;
    // float delta;
public:
    TUI(SketchManager& manager, StreamService& service);
    void run();
    // void handleInput(int choice);
};
#endif // TUI_HPP
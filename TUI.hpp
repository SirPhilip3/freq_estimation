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
    bool isOfflineMode; 
public:
    bool running = true; // Flag to control the main loop
    TUI(SketchManager& manager); //! usato solo se voglio usare la TUI con lo stream offline
    TUI(SketchManager& manager, StreamService& service);

    // destructor to clean up resources only 
    ~TUI();

    void run();
};
#endif // TUI_HPP
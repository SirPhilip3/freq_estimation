#ifndef REPLAYSERCVICE_HPP
#define REPLAYSERCVICE_HPP

#include <iostream>
#include "SketchManager.hpp"

class StaticStreamService {
    private:
        SketchManager& sketchManager;
        std::string resource;
        bool from_file = false;

    public:
        StaticStreamService(SketchManager& manager, const std::string& resource, bool from_file = false) : sketchManager(manager), resource(resource), from_file(from_file) {};
        void run();
        

};

#endif 
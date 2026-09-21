#ifndef OFFLINESTREAMSERVICE_HPP
#define OFFLINESTREAMSERVICE_HPP

#include <iostream>
#include "SketchManager.hpp"

class OfflineStreamService {
    private:
        SketchManager& sketchManager; //! input stream since i want to stream like this unzip -p archive.zip | ./my_program 
        bool from_file = false;

    public:
        OfflineStreamService(SketchManager& manager, bool from_file = false) : sketchManager(manager), from_file(from_file) {};
        void run(std::istream& input_stream);
};

#endif 
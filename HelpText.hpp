#ifndef HELP_TEXT_HPP
#define HELP_TEXT_HPP

inline constexpr const char* HELP_TEXT = R"(Available commands:

  help
      Display this help message.
    
  start 
      Start the program and begin processing input arriving from Blitzortung. 
      Optionally, you can specify the time that the program should run for in seconds.
      Example: start <seconds>

  stop
      Stop the input stream. Query will still be possible, but no new elements will be processed.

  sketch <sketch_id>
      Select the sketches to use.

      Available sketches:
        ms    Misra-Gries
        cm    Count-Min
        cs    Count-Sketch
      
      Example: sketch ms cm cs

      Note: Duplicate sketches will be ignored. Only the first 3 values will be considered.

  epsilon <value>
      Set the error parameter.

  delta <value>
      Set the confidence parameter.

  estimate <element>
      Estimate the frequency of an element.

  exit
  quit
      Exit the program.
)";

#endif
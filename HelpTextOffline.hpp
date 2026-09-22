#ifndef HELP_TEXT_OFFLINE_HPP
#define HELP_TEXT_OFFLINE_HPP

inline constexpr const char* HELP_TEXT_OFFLINE = R"(Available commands:

  help
      Display this help message.

  estimate <element>
      Estimate the frequency of an element.

  validate <element>
      Compare sketch estimates with the exact frequency. ( if enabled )
  
  print
        Print the current state of the sketches.

  exit
  quit
      Exit the program.
)";

//! should also add this to the implementation 
//   stats
//         Print the statistics of the program, including total delay, decypher delay, and insertion delay.
        
#endif
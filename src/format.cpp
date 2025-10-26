#include <string>

#include "format.h"

using std::string;
using std::to_string;

// TODO: Complete this helper function
// INPUT: Long int measuring seconds
// OUTPUT: HH:MM:SS
// REMOVE: [[maybe_unused]] once you define the function
string Format::ElapsedTime(long seconds) { 
    long int hours{0};
    long int mins{0};
    long int secs{0};
    hours = seconds/3600;
    mins = (seconds % 3600) / 60;
    secs = (seconds % 3600) % 60;
    string sec_str = to_string(secs);
    sec_str.insert(0, 2 - sec_str.length(),'0');
    string mins_str = to_string(mins);
    mins_str.insert(0, 2 - mins_str.length(),'0');
    return (to_string(hours)) + ":" + mins_str + ":" + sec_str;
     }
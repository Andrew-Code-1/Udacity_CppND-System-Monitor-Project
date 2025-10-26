#include "processor.h"
#include "linux_parser.h"

// TODO: Return the aggregate CPU utilization
float Processor::Utilization() { 
    float Tot_Jiffies = LinuxParser::Jiffies();
    float Act_Jiffies = LinuxParser::ActiveJiffies();
    return (1.0 * (Act_Jiffies/ Tot_Jiffies)); }

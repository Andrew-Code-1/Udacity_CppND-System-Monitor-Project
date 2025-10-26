#include <unistd.h>
#include <cstddef>
#include <set>
#include <string>
#include <vector>

#include "linux_parser.h"
#include "process.h"
#include "processor.h"
#include "system.h"

using std::set;
using std::size_t;
using std::string;
using std::vector;
using std::sort;

// TODO: Return the system's CPU
Processor& System::Cpu() { return cpu_; }

// TODO: Return a container composed of the system's processes - complete
vector<Process>& System::Processes() { 
    processes_.clear();
    vector<int> Pids = LinuxParser::Pids();
   for (auto i : Pids){
        Process Pid(i);
        processes_.push_back(Process(Pid));
    }
    std::sort(processes_.begin(),processes_.end());
    return processes_; 
    }

// TODO: Return the system's kernel identifier (string) - Complete
std::string System::Kernel() { return LinuxParser::Kernel(); }

// TODO: Return the system's memory utilization - Complete
float System::MemoryUtilization() { return LinuxParser::MemoryUtilization(); }

// TODO: Return the operating system name - Complete
std::string System::OperatingSystem() { return LinuxParser::OperatingSystem(); }

// TODO: Return the number of processes actively running on the system
int System::RunningProcesses() { return LinuxParser::RunningProcesses(); }

// TODO: Return the total number of processes on the system - Complete
int System::TotalProcesses() { return LinuxParser::TotalProcesses(); }

// TODO: Return the number of seconds since the system started running - Complete
long int System::UpTime() { return LinuxParser::UpTime(); }
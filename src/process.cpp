#include <unistd.h>
#include <cctype>
#include <sstream>
#include <string>
#include <vector>

#include "process.h"
#include "linux_parser.h"

using std::string;
using std::to_string;
using std::vector;
using std::stol;

Process::Process(int pid){
    pid_ = pid;
}

// TODO: Return this process's ID - complete
int Process::Pid() { return pid_; }

// TODO: Return this process's CPU utilization
float Process::CpuUtilization() const{ 
    //return (static_cast<float>(LinuxParser::ActiveJiffies(pid_)))/((static_cast<float>(LinuxParser::UpTime()))-(static_cast<float>(LinuxParser::UpTime(pid_))));
    //return LinuxParser::ActiveJiffies(pid_);
    return LinuxParser::ProcessCpuUtil(pid_);
     }

// TODO: Return the command that generated this process - complete
string Process::Command() { return LinuxParser::Command(pid_); }

// TODO: Return this process's memory utilization - complete
string Process::Ram() { return LinuxParser::Ram(pid_); }

// TODO: Return the user (name) that generated this process - complete
string Process::User() { return LinuxParser::User(pid_); }

// TODO: Return the age of this process (in seconds) - complete
long int Process::UpTime() { return LinuxParser::UpTime() - LinuxParser::UpTime(pid_); }

// TODO: Overload the "less than" comparison operator for Process objects
// REMOVE: [[maybe_unused]] once you define the function
bool Process::operator<(Process const& a) const{ return a.CpuUtilization() < CpuUtilization(); }
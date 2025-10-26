#include <dirent.h>
#include <unistd.h>
#include <string>
#include <vector>

#include "linux_parser.h"

using std::stof;
using std::stol;
using std::stoi;
using std::string;
using std::to_string;
using std::vector;

// DONE: An example of how to read data from the filesystem
string LinuxParser::OperatingSystem() {
  string line;
  string key;
  string value;
  std::ifstream filestream(kOSPath);
  if (filestream.is_open()) {
    while (std::getline(filestream, line)) {
      std::replace(line.begin(), line.end(), ' ', '_');
      std::replace(line.begin(), line.end(), '=', ' ');
      std::replace(line.begin(), line.end(), '"', ' ');
      std::istringstream linestream(line);
      while (linestream >> key >> value) {
        if (key == "PRETTY_NAME") {
          std::replace(value.begin(), value.end(), '_', ' ');
          return value;
        }
      }
    }
  }
  return value;
}

// DONE: An example of how to read data from the filesystem
string LinuxParser::Kernel() {
  string os, version, kernel;
  string line;
  std::ifstream stream(kProcDirectory + kVersionFilename);
  if (stream.is_open()) {
    std::getline(stream, line);
    std::istringstream linestream(line);
    linestream >> os >> version >> kernel;
  }
  return kernel;
}

// BONUS: Update this to use std::filesystem
vector<int> LinuxParser::Pids() {
  vector<int> pids;
  DIR* directory = opendir(kProcDirectory.c_str());
  struct dirent* file;
  while ((file = readdir(directory)) != nullptr) {
    // Is this a directory?
    if (file->d_type == DT_DIR) {
      // Is every character of the name a digit?
      string filename(file->d_name);
      if (std::all_of(filename.begin(), filename.end(), isdigit)) {
        int pid = stoi(filename);
        pids.push_back(pid);
      }
    }
  }
  closedir(directory);
  return pids;
}

// TODO: Read and return the system memory utilization - Complete
float LinuxParser::MemoryUtilization() {
  float mem_Total;
  float mem_Free;
  float mem_Buffer;
  string line;
  string key;
  float value;
  string units;
  std::ifstream stream(kProcDirectory + kMeminfoFilename);
   if (stream.is_open()) {
    while (std::getline(stream, line)) {
      std::istringstream linestream(line);
      while (linestream >> key >> value >> units) {
        if (key == "MemTotal:") {
          mem_Total = value;
        }
         if (key == "MemFree:") {
          mem_Free = value;
        }
         if (key == "Buffers:") {
          mem_Buffer = value;
        }
}
    }
   }
   return 1.0 - (mem_Free/(mem_Total - mem_Buffer));
}
// TODO: Read and return the system uptime - Complete
long LinuxParser::UpTime() {
  string line;
  long UpTime;
  std::ifstream stream(kProcDirectory + kUptimeFilename);
  if (stream.is_open()) {
    std::getline(stream, line);
    std::istringstream linestream(line);
    linestream >> UpTime;
  }
  return UpTime;
}

// TODO: Read and return the number of jiffies for the system - Complete
long LinuxParser::Jiffies() { 
  return (LinuxParser::ActiveJiffies() + LinuxParser::IdleJiffies()); }

// TODO: Read and return the number of active jiffies for a PID - complete
// REMOVE: [[maybe_unused]] once you define the function
//source: https://stackoverflow.com/questions/39066998/what-are-the-meaning-of-values-at-proc-pid-stat
long LinuxParser::ActiveJiffies(int pid) { 
  string line;
  string key;
  long value;
  long utime;
  long stime;
  long cutime;
  long cstime;
  std::ifstream stream(kProcDirectory + to_string(pid) + kStatFilename); 
  if (stream.is_open()) {
    std::getline(stream, line);
    std::istringstream linestream(line);
    for (int i=0; i<13; i++){
      linestream >> value;
    }
    linestream >> utime >> stime >> cutime>> cstime;
  }
  return (utime+stime+cutime+cstime)/sysconf(_SC_CLK_TCK); }

// TODO: Read and return the number of active jiffies for the system - Complete
long LinuxParser::ActiveJiffies() { 
  vector<string> values = LinuxParser::CpuUtilization();
  return (stof(values[kUser_])+stof(values[kNice_])+stof(values[kSystem_])+stof(values[kSoftIRQ_])+stof(values[kSteal_])+stof(values[kGuest_])+stof(values[kGuestNice_]));
 }

// TODO: Read and return the number of idle jiffies for the system - Complete
long LinuxParser::IdleJiffies() { 
  vector<string> values = LinuxParser::CpuUtilization();
  return (stof(values[kIdle_])+stof(values[kIOwait_])); 
  }

// TODO: Read and return CPU utilization - Complete
vector<string> LinuxParser::CpuUtilization() { 
  string line;
  string key;
  string value;
  std::vector<string> cpu_values;
 std::ifstream stream(kProcDirectory + kStatFilename); 
 if (stream.is_open()) {
    while (std::getline(stream, line)) {
      std::istringstream linestream(line);
      linestream >> key;
      while (linestream >> value) {
          cpu_values.push_back(value);
        }
      }      
    }  
  return cpu_values; }

// TODO: Read and return the total number of processes - complete
int LinuxParser::TotalProcesses() { 
  string line;
  string key;
  int value;
  int tot_proc;
 std::ifstream stream(kProcDirectory + kStatFilename); 
 if (stream.is_open()) {
    while (std::getline(stream, line)) {
      std::istringstream linestream(line);
      while (linestream >> key >> value) {
        if (key == "processes") {
          tot_proc = value;
        }
      }      
    }  
}
  return tot_proc;
}

// TODO: Read and return the number of running processes- complete
int LinuxParser::RunningProcesses() { 
  string line;
  string key;
  int value;
  int run_proc;
 std::ifstream stream(kProcDirectory + kStatFilename); 
 if (stream.is_open()) {
    while (std::getline(stream, line)) {
      std::istringstream linestream(line);
      while (linestream >> key >> value) {
        if (key == "procs_running") {
          run_proc = value;
        }
      }      
    }  
}
  return run_proc;
 }

// TODO: Read and return the command associated with a process - complete
// REMOVE: [[maybe_unused]] once you define the function
string LinuxParser::Command(int pid) { 
 string line;
  string command;
  std::ifstream stream(kProcDirectory + to_string(pid) + kCmdlineFilename); 
  if (stream.is_open()) {
    std::getline(stream, line);
    std::istringstream linestream(line);
    linestream >> command;
  }
  return command; }

// TODO: Read and return the memory used by a process - complete
// REMOVE: [[maybe_unused]] once you define the function
string LinuxParser::Ram(int pid) { 
 string line;
  string Ram;
  string key;
  string value;
  string units;
  int Ram_int;
  int Ram_int_conv;
  std::ifstream stream(kProcDirectory + to_string(pid) + kStatusFilename); 
  if (stream.is_open()) {
   while(std::getline(stream, line)){
    std::istringstream linestream(line);
   while (linestream >> key >> value >> units) {
        if (key == "VmSize:") {
          Ram = value;
        }
  }}
  Ram_int = stoi(Ram);
  Ram_int_conv = Ram_int/1024; //convert kb to mb
  Ram = to_string(Ram_int_conv);
 }
  return Ram; 
}

// TODO: Read and return the user ID associated with a process - complete
// REMOVE: [[maybe_unused]] once you define the function
string LinuxParser::Uid(int pid) { 
  string line;
  string userID;
  string key;
  string value;
  std::ifstream stream(kProcDirectory + to_string(pid) + kStatusFilename); 
  if (stream.is_open()) {
   while(std::getline(stream, line)){
    std::istringstream linestream(line);
   while (linestream >> key >> value) {
        if (key == "Uid:") {
          userID = value;
        }
  }}
 }
  return userID; 
 }

// TODO: Read and return the user associated with a process - complete
// REMOVE: [[maybe_unused]] once you define the function
string LinuxParser::User(int pid) { 
  string userID = LinuxParser::Uid(pid);
  string line;
  string key;
  string value;
  string User;
  string userID_value;
  std::ifstream stream(kPasswordPath); 
  if (stream.is_open()) {
   while(std::getline(stream, line)){
    std::replace(line.begin(),line.end(),':',' ');
    std::istringstream linestream(line);
   while (linestream >> key >> value >> userID_value) {
        if (userID_value == userID) {
          User = key;
        }
  }}
 }
  return User; 
   }

// TODO: Read and return the uptime of a process - complete
// REMOVE: [[maybe_unused]] once you define the function
long LinuxParser::UpTime(int pid) { 
  string line;
  string value;
  long UpTime;
  std::ifstream stream(kProcDirectory + to_string(pid) + kStatFilename); 
  if (stream.is_open()) {
    std::getline(stream, line);
    std::istringstream linestream(line);
    for (int i=0; i<21; i++){
      linestream >> value;
    }
    linestream >> UpTime;
  }
  return UpTime / sysconf(_SC_CLK_TCK);
}

//Return the CPU utilization for a process
//source: https://stackoverflow.com/questions/16726779/how-do-i-get-the-total-cpu-usage-of-an-application-from-proc-pid-stat/16736599#16736599
float LinuxParser::ProcessCpuUtil(int pid){
  string line;
  string key;
  string value;
  float utime;
  float stime;
  float cutime;
  float cstime;
  float starttime;
  float hertz;
  float usage;
  float total_time;
  float seconds;
  std::ifstream stream(kProcDirectory + to_string(pid) + kStatFilename); 
  if (stream.is_open()) {
    std::getline(stream, line);
    std::istringstream linestream(line);
    for (int i=0; i<13; i++){
      linestream >> value;
    }
    linestream >> utime >> stime >> cutime>> cstime;
    for (int i=0; i<4; i++){
      linestream >> value;
    }
    linestream >> starttime;
  }
  hertz=(float)(sysconf(_SC_CLK_TCK));
  total_time=(float)(utime+stime+cutime+cstime);
  seconds=(float)(LinuxParser::UpTime())- starttime/hertz;
  usage = total_time/hertz/seconds;
  return usage;
}

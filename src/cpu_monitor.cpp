#include "cpu_monitor.h"
#include <fstream>
#include <sstream>
#include <iostream>

CPUMonitor::CPUMonitor() {
    // Initialize by parsing /proc/stat to get the number of cores
    parseProcStat();
}

CPUMonitor::~CPUMonitor() {
    // Nothing to clean up
}

void CPUMonitor::update() {
    parseProcStat();
}

void CPUMonitor::parseProcStat() {
    std::ifstream file("/proc/stat");
    if (!file.is_open()) {
        std::cerr << "Error: Cannot open /proc/stat" << std::endl;
        return;
    }
    
    std::string line;
    std::vector<CPUCore> new_cores;
    
    // Skip the first line (overall CPU stats)
    std::getline(file, line);
    
    int core_id = 0;
    while (std::getline(file, line)) {
        if (line.substr(0, 3) != "cpu") {
            break; // We've reached the end of CPU lines
        }
        
        std::istringstream iss(line);
        std::string cpu_name;
        unsigned long long user, nice, system, idle, iowait, irq, softirq, steal;
        
        iss >> cpu_name >> user >> nice >> system >> idle >> iowait >> irq >> softirq >> steal;
        
        CPUCore core;
        core.id = core_id++;
        core.idle_time = idle + iowait;
        core.total_time = user + nice + system + idle + iowait + irq + softirq + steal;
        
        // Find existing core or create new one
        if (static_cast<size_t>(core.id) < cores_.size()) {
            core.prev_idle = cores_[core.id].idle_time;
            core.prev_total = cores_[core.id].total_time;
        } else {
            core.prev_idle = core.idle_time;
            core.prev_total = core.total_time;
        }
        
        core.utilization = calculateUtilization(core);
        new_cores.push_back(core);
    }
    
    cores_ = new_cores;
    file.close();
}

double CPUMonitor::calculateUtilization(CPUCore& core) {
    unsigned long long idle_delta = core.idle_time - core.prev_idle;
    unsigned long long total_delta = core.total_time - core.prev_total;
    
    if (total_delta == 0) {
        return 0.0;
    }
    
    double utilization = 100.0 * (1.0 - (double)idle_delta / (double)total_delta);
    return std::max(0.0, std::min(100.0, utilization));
}

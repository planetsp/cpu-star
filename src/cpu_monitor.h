#pragma once

#include <vector>
#include <string>

struct CPUCore {
    int id;
    double utilization;
    unsigned long long idle_time;
    unsigned long long total_time;
    unsigned long long prev_idle;
    unsigned long long prev_total;
};

class CPUMonitor {
public:
    CPUMonitor();
    ~CPUMonitor();
    
    void update();
    const std::vector<CPUCore>& getCores() const { return cores_; }
    int getCoreCount() const { return cores_.size(); }
    
private:
    std::vector<CPUCore> cores_;
    void parseProcStat();
    double calculateUtilization(CPUCore& core);
};

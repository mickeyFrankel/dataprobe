#ifndef CPU_MONITOR_HPP
#define CPU_MONITOR_HPP

#include <string>

class CpuMonitor {
public:
    CpuMonitor();
    double get_cpu_usage(); // Returns % usage (e.g. 34.2)

private:
    long prev_idle_time;
    long prev_total_time;

    std::pair<long, long> read_cpu_times(); // (idle_time, total_time)
};

#endif

#include "cpu_monitor.hpp"
#include <fstream>
#include <sstream>
#include <thread>
#include <chrono>

CpuMonitor::CpuMonitor() {
    auto [idle, total] = read_cpu_times();
    prev_idle_time = idle;
    prev_total_time = total;
}

std::pair<long, long> CpuMonitor::read_cpu_times() {
    std::ifstream file("/proc/stat");
    std::string line;
    std::getline(file, line); // Read the first line (aggregate CPU)

    std::istringstream iss(line);
    std::string cpu;
    long user, nice, system, idle, iowait, irq, softirq, steal;

    iss >> cpu >> user >> nice >> system >> idle >> iowait >> irq >> softirq >> steal;

    long idle_time = idle + iowait;
    long total_time = user + nice + system + idle + iowait + irq + softirq + steal;

    return {idle_time, total_time};
}

double CpuMonitor::get_cpu_usage() {
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    auto [idle, total] = read_cpu_times();

    long delta_idle = idle - prev_idle_time;
    long delta_total = total - prev_total_time;

    prev_idle_time = idle;
    prev_total_time = total;

    if (delta_total == 0) return 0.0;
    return (100.0 * (delta_total - delta_idle)) / delta_total;
}

#include "../include/cpu_monitor.hpp"
#include "../include/utils/logger.hpp"

#include <iostream>
#include <chrono>
#include <thread>

int main(){
    CpuMonitor monitor;
    Logger logger("logs/metrics.log");

    while(true) {
        double cpu_usage = monitor.get_cpu_usage();
        logger.log("CPU Usage: " + std::to_string(cpu_usage) + "%");
        std::this_thread::sleep_for(std::chrono::seconds(1)); // Log every second
    }
    return 0;
}
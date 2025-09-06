#pragma once

#include <string>
#include <chrono>
#include <cstring>
#include "logger.h"

// Include OpenGL for GPU info
#include <glad/glad.h>

#ifdef WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

// Prevent APIENTRY redefinition
#ifdef APIENTRY
#undef APIENTRY
#endif

#include <windows.h>
#include <psapi.h>
#include <pdh.h>
#include <pdhmsg.h>
#pragma comment(lib, "pdh.lib")
#pragma comment(lib, "psapi.lib")
#endif

struct SystemStats
{
    float cpu_usage = 0.0f;        // CPU usage percentage (0-100)
    float memory_usage = 0.0f;     // Memory usage percentage (0-100)
    size_t memory_used_mb = 0;     // Memory used in MB
    size_t memory_total_mb = 0;    // Total memory in MB
    std::string gpu_name = "Unknown";
    float gpu_usage = 0.0f;        // GPU usage percentage (0-100)
};

class SystemMonitor
{
private:
#ifdef WIN32
    PDH_HQUERY cpu_query;
    PDH_HCOUNTER cpu_counter;
    bool pdh_initialized;
    std::chrono::steady_clock::time_point last_update;
    static const int UPDATE_INTERVAL_MS = 1000; // Update every 1 second
#endif

public:
    SystemMonitor();
    ~SystemMonitor();
    
    bool initialize();
    void shutdown();
    void update();
    const SystemStats& get_stats() const { return stats; }
    
private:
    SystemStats stats;
    
    void update_cpu_usage();
    void update_memory_usage();
    void update_gpu_info();
};

// Implementation
inline SystemMonitor::SystemMonitor() 
#ifdef WIN32
    : cpu_query(nullptr), cpu_counter(nullptr), pdh_initialized(false)
#endif
{
    last_update = std::chrono::steady_clock::now();
}

inline SystemMonitor::~SystemMonitor()
{
    shutdown();
}

inline bool SystemMonitor::initialize()
{
#ifdef WIN32
    PDH_STATUS status = PdhOpenQuery(NULL, NULL, &cpu_query);
    if (status != ERROR_SUCCESS)
    {
        LOG_ERROR("Failed to open PDH query: {}", status);
        return false;
    }
    
    status = PdhAddEnglishCounterA(cpu_query, "\\Processor(_Total)\\% Processor Time", NULL, &cpu_counter);
    if (status != ERROR_SUCCESS)
    {
        LOG_ERROR("Failed to add CPU counter: {}", status);
        PdhCloseQuery(cpu_query);
        return false;
    }
    
    // Initial collection to establish baseline
    PdhCollectQueryData(cpu_query);
    
    pdh_initialized = true;
    LOG_INFO("System monitor initialized successfully");
    return true;
#else
    // For non-Windows platforms, return true but monitoring will show placeholder values
    LOG_WARN("System monitoring not fully implemented for this platform");
    return true;
#endif
}

inline void SystemMonitor::shutdown()
{
#ifdef WIN32
    if (pdh_initialized)
    {
        if (cpu_counter)
        {
            PdhRemoveCounter(cpu_counter);
            cpu_counter = nullptr;
        }
        
        if (cpu_query)
        {
            PdhCloseQuery(cpu_query);
            cpu_query = nullptr;
        }
        
        pdh_initialized = false;
        LOG_INFO("System monitor shutdown");
    }
#endif
}

inline void SystemMonitor::update()
{
    auto now = std::chrono::steady_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(now - last_update);
    
    // Only update once per second to avoid excessive system calls
    if (duration.count() < UPDATE_INTERVAL_MS)
        return;
        
    last_update = now;
    
    update_cpu_usage();
    update_memory_usage();
    update_gpu_info();
}

inline void SystemMonitor::update_cpu_usage()
{
#ifdef WIN32
    if (!pdh_initialized)
        return;
        
    PDH_STATUS status = PdhCollectQueryData(cpu_query);
    if (status == ERROR_SUCCESS)
    {
        PDH_FMT_COUNTERVALUE counter_value;
        status = PdhGetFormattedCounterValue(cpu_counter, PDH_FMT_DOUBLE, NULL, &counter_value);
        if (status == ERROR_SUCCESS)
        {
            stats.cpu_usage = static_cast<float>(counter_value.doubleValue);
            // Clamp to reasonable range
            if (stats.cpu_usage > 100.0f) stats.cpu_usage = 100.0f;
            if (stats.cpu_usage < 0.0f) stats.cpu_usage = 0.0f;
        }
    }
#else
    // Placeholder for non-Windows platforms
    stats.cpu_usage = 0.0f;
#endif
}

inline void SystemMonitor::update_memory_usage()
{
#ifdef WIN32
    MEMORYSTATUSEX mem_status;
    mem_status.dwLength = sizeof(mem_status);
    
    if (GlobalMemoryStatusEx(&mem_status))
    {
        stats.memory_total_mb = static_cast<size_t>(mem_status.ullTotalPhys / (1024 * 1024));
        stats.memory_used_mb = static_cast<size_t>((mem_status.ullTotalPhys - mem_status.ullAvailPhys) / (1024 * 1024));
        stats.memory_usage = static_cast<float>(stats.memory_used_mb) / static_cast<float>(stats.memory_total_mb) * 100.0f;
    }
#else
    // Placeholder for non-Windows platforms
    stats.memory_usage = 0.0f;
    stats.memory_used_mb = 0;
    stats.memory_total_mb = 8192; // 8GB placeholder
#endif
}

inline void SystemMonitor::update_gpu_info()
{
    // GPU monitoring is complex and platform-specific
    // For now, we'll show basic OpenGL renderer info
    static bool gpu_name_obtained = false;
    
    if (!gpu_name_obtained)
    {
        // Check if OpenGL context is available
        const char* renderer = reinterpret_cast<const char*>(glGetString(GL_RENDERER));
        if (renderer && strlen(renderer) > 0)
        {
            stats.gpu_name = std::string(renderer);
            gpu_name_obtained = true;
        }
        else
        {
            stats.gpu_name = "Unknown GPU";
            gpu_name_obtained = true; // Don't keep trying
        }
    }
    
    // GPU usage is difficult to get without vendor-specific APIs
    // For now, show placeholder (could be expanded with NVML/ADL later)
    stats.gpu_usage = 0.0f;
}
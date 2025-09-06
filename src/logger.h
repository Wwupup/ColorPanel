#pragma once

#include <spdlog/spdlog.h>
#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/sinks/rotating_file_sink.h>
#include <filesystem>
#include <memory>

class Logger
{
private:
    static std::shared_ptr<spdlog::logger> s_logger;
    
public:
    // Initialize logger with file output
    static void init();
    
    // Get logger instance
    static std::shared_ptr<spdlog::logger>& get_logger() { return s_logger; }
    
    // Shutdown logger
    static void shutdown();
};

// Initialize static member
std::shared_ptr<spdlog::logger> Logger::s_logger;

inline void Logger::init()
{
    try
    {
        // Ensure logs directory exists
        std::filesystem::path logs_dir = "logs";
        if (!std::filesystem::exists(logs_dir))
        {
            std::filesystem::create_directories(logs_dir);
        }
        
        // Create rotating file sink (5MB max, 3 backup files)
        auto file_sink = std::make_shared<spdlog::sinks::rotating_file_sink_mt>(
            "logs/ColorPanel.log", 
            1024 * 1024 * 5,  // 5MB
            3                 // 3 backup files
        );
        
        // Set pattern: [timestamp] [level] message
        file_sink->set_pattern("[%Y-%m-%d %H:%M:%S.%e] [%l] %v");
        
        // Create logger
        s_logger = std::make_shared<spdlog::logger>("ColorPanel", file_sink);
        s_logger->set_level(spdlog::level::info);
        s_logger->flush_on(spdlog::level::info);
        
        // Register logger
        spdlog::register_logger(s_logger);
        
        s_logger->info("Logger initialized successfully");
    }
    catch (const spdlog::spdlog_ex& ex)
    {
        // Fallback: create console logger if file logger fails
        s_logger = spdlog::default_logger();
        s_logger->error("Log initialization failed: {}", ex.what());
    }
}

inline void Logger::shutdown()
{
    if (s_logger)
    {
        s_logger->info("Logger shutting down");
        s_logger->flush();
    }
    spdlog::shutdown();
}

// Convenience macros
#define LOG_TRACE(...)    Logger::get_logger()->trace(__VA_ARGS__)
#define LOG_DEBUG(...)    Logger::get_logger()->debug(__VA_ARGS__)
#define LOG_INFO(...)     Logger::get_logger()->info(__VA_ARGS__)
#define LOG_WARN(...)     Logger::get_logger()->warn(__VA_ARGS__)
#define LOG_ERROR(...)    Logger::get_logger()->error(__VA_ARGS__)
#define LOG_CRITICAL(...) Logger::get_logger()->critical(__VA_ARGS__)
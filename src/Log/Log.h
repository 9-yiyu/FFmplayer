//
// Created by 30746 on 2025/11/25.
//

#ifndef FFMPLAYER_LOG_H
#define FFMPLAYER_LOG_H
#include "spdlog/spdlog.h"
#include "spdlog/logger.h"
#include <memory>

class Log {
public:
    static void init();
    static std::shared_ptr<spdlog::logger>& getLogger() { return s_logger; }

private:
    static std::shared_ptr<spdlog::logger> s_logger;
};

// 日志宏定义，方便使用
#define LOG_TRACE(...)    ::Log::getLogger()->trace(__VA_ARGS__)
#define LOG_DEBUG(...)    ::Log::getLogger()->debug(__VA_ARGS__)
#define LOG_INFO(...)     ::Log::getLogger()->info(__VA_ARGS__)
#define LOG_WARNING(...)     ::Log::getLogger()->warn(__VA_ARGS__)
#define LOG_ERROR(...)    ::Log::getLogger()->error(__VA_ARGS__)
#define LOG_CRITICAL(...) ::Log::getLogger()->critical(__VA_ARGS__)


#endif //FFMPLAYER_LOG_H

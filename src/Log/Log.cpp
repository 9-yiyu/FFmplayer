//
// Created by 30746 on 2025/11/25.
//

#include "Log.h"
#include "spdlog/sinks/stdout_color_sinks.h"
#include "spdlog/sinks/rotating_file_sink.h"
#include "spdlog/sinks/daily_file_sink.h"

std::shared_ptr<spdlog::logger> Log::s_logger;

void Log::init() {
    // 设置全局UTF-8编码
#ifdef _WIN32
    system("chcp 65001");  // 设置控制台为UTF-8编码
#endif

    // 创建控制台sink（带颜色）
    auto console_sink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
    console_sink->set_level(spdlog::level::trace);

    // 创建文件sink（每日轮转）
    auto daily_file_sink = std::make_shared<spdlog::sinks::daily_file_sink_mt>("logs/ffmplayer.log", 0, 0);
    daily_file_sink->set_level(spdlog::level::trace);

    // 创建文件sink（大小轮转）
    auto rotating_file_sink = std::make_shared<spdlog::sinks::rotating_file_sink_mt>(
            "logs/ffmplayer_latest.log", 1024*1024*5, 3);
    rotating_file_sink->set_level(spdlog::level::trace);

    // 创建logger并注册sinks
    s_logger = std::make_shared<spdlog::logger>("FFmplayer",
                                                spdlog::sinks_init_list{console_sink, daily_file_sink, rotating_file_sink});

    // 设置logger级别
    s_logger->set_level(spdlog::level::trace);

    // 设置日志格式，包含文件名
    s_logger->set_pattern("[%Y-%m-%d %H:%M:%S.%e] [FFmplayer-%s] [%^%l%$] [%t] [Line:%#] %v");

    // 注册到全局registry
    spdlog::register_logger(s_logger);

    // 设置为默认logger
    spdlog::set_default_logger(s_logger);

    // 确保输出为UTF-8
    spdlog::flush_on(spdlog::level::trace);
}
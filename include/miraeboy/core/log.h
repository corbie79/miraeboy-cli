#pragma once

#include <spdlog/spdlog.h>

namespace miraeboy::log {

void init();

spdlog::logger& core();
spdlog::logger& renderer();
spdlog::logger& physics();
spdlog::logger& audio();

} // namespace miraeboy::log

// Convenience macros
#define MB_LOG_INFO(...)    miraeboy::log::core().info(__VA_ARGS__)
#define MB_LOG_WARN(...)    miraeboy::log::core().warn(__VA_ARGS__)
#define MB_LOG_ERROR(...)   miraeboy::log::core().error(__VA_ARGS__)
#define MB_LOG_DEBUG(...)   miraeboy::log::core().debug(__VA_ARGS__)

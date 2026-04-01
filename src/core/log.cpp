#include "miraeboy/core/log.h"

#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/sinks/basic_file_sink.h>

namespace miraeboy::log {

static std::shared_ptr<spdlog::logger> s_core;
static std::shared_ptr<spdlog::logger> s_renderer;
static std::shared_ptr<spdlog::logger> s_physics;
static std::shared_ptr<spdlog::logger> s_audio;

void init() {
    auto console_sink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
    console_sink->set_pattern("[%H:%M:%S.%e] [%n] [%^%l%$] %v");

    auto file_sink = std::make_shared<spdlog::sinks::basic_file_sink_mt>("miraeboy.log", true);
    file_sink->set_pattern("[%Y-%m-%d %H:%M:%S.%e] [%n] [%l] %v");

    std::vector<spdlog::sink_ptr> sinks{console_sink, file_sink};

    s_core = std::make_shared<spdlog::logger>("CORE", sinks.begin(), sinks.end());
    s_renderer = std::make_shared<spdlog::logger>("RENDER", sinks.begin(), sinks.end());
    s_physics = std::make_shared<spdlog::logger>("PHYSICS", sinks.begin(), sinks.end());
    s_audio = std::make_shared<spdlog::logger>("AUDIO", sinks.begin(), sinks.end());

    s_core->set_level(spdlog::level::debug);
    s_renderer->set_level(spdlog::level::debug);
    s_physics->set_level(spdlog::level::debug);
    s_audio->set_level(spdlog::level::debug);

    spdlog::register_logger(s_core);
    spdlog::register_logger(s_renderer);
    spdlog::register_logger(s_physics);
    spdlog::register_logger(s_audio);
}

spdlog::logger& core() { return *s_core; }
spdlog::logger& renderer() { return *s_renderer; }
spdlog::logger& physics() { return *s_physics; }
spdlog::logger& audio() { return *s_audio; }

} // namespace miraeboy::log

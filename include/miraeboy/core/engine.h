#pragma once

#include <memory>
#include <string>

namespace miraeboy {

class Renderer;
class PhysicsWorld;
class AudioEngine;
class TaskScheduler;
class SceneManager;

struct EngineConfig {
    std::string window_title = "Miraeboy Engine";
    uint32_t window_width = 1280;
    uint32_t window_height = 720;
    bool vsync = true;
    bool enable_debug_ui = true;
    uint32_t task_threads = 0; // 0 = auto-detect
};

class Engine {
public:
    explicit Engine(const EngineConfig& config = {});
    ~Engine();

    Engine(const Engine&) = delete;
    Engine& operator=(const Engine&) = delete;

    bool initialize();
    void run();
    void shutdown();

    Renderer& renderer();
    PhysicsWorld& physics();
    AudioEngine& audio();
    TaskScheduler& tasks();
    SceneManager& scenes();

    bool is_running() const { return running_; }
    double delta_time() const { return delta_time_; }

private:
    void main_loop();
    void update(double dt);
    void render();

    EngineConfig config_;
    bool running_ = false;
    double delta_time_ = 0.0;

    struct Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace miraeboy

#include "miraeboy/miraeboy.h"
#include "miraeboy/core/log.h"
#include "miraeboy/renderer/renderer.h"
#include "miraeboy/ecs/scene.h"
#include "miraeboy/physics/physics_world.h"
#include "miraeboy/audio/audio_engine.h"
#include "miraeboy/debug/debug_ui.h"
#include "miraeboy/utils/task_scheduler.h"

#include <chrono>

namespace miraeboy {

struct Engine::Impl {
    Renderer renderer;
    PhysicsWorld physics;
    AudioEngine audio;
    TaskScheduler tasks;
    SceneManager scenes;
    std::unique_ptr<DebugUI> debug_ui;
};

Engine::Engine(const EngineConfig& config)
    : config_(config), impl_(std::make_unique<Impl>()) {}

Engine::~Engine() {
    shutdown();
}

bool Engine::initialize() {
    log::init();
    MB_LOG_INFO("Initializing Miraeboy Engine v{}.{}.{}",
        MIRAEBOY_VERSION_MAJOR, MIRAEBOY_VERSION_MINOR, MIRAEBOY_VERSION_PATCH);

    if (!impl_->tasks.initialize()) {
        MB_LOG_ERROR("Failed to initialize task scheduler");
        return false;
    }

    RenderConfig render_config{};
    render_config.width = config_.window_width;
    render_config.height = config_.window_height;
    render_config.vsync = config_.vsync;
    impl_->renderer = Renderer(render_config);

    if (!impl_->renderer.initialize(nullptr)) {
        MB_LOG_ERROR("Failed to initialize renderer");
        return false;
    }

    if (!impl_->physics.initialize()) {
        MB_LOG_ERROR("Failed to initialize physics");
        return false;
    }

    if (!impl_->audio.initialize()) {
        MB_LOG_ERROR("Failed to initialize audio");
        return false;
    }

    if (config_.enable_debug_ui) {
        impl_->debug_ui = std::make_unique<DebugUI>(*this);
        impl_->debug_ui->initialize(impl_->renderer);
    }

    running_ = true;
    MB_LOG_INFO("Engine initialized successfully");
    return true;
}

void Engine::run() {
    MB_LOG_INFO("Starting main loop");
    main_loop();
}

void Engine::shutdown() {
    if (!running_) return;
    running_ = false;

    MB_LOG_INFO("Shutting down engine");

    if (impl_->debug_ui) {
        impl_->debug_ui->shutdown();
    }
    impl_->audio.shutdown();
    impl_->physics.shutdown();
    impl_->renderer.shutdown();
    impl_->tasks.shutdown();

    MB_LOG_INFO("Engine shut down complete");
}

Renderer& Engine::renderer() { return impl_->renderer; }
PhysicsWorld& Engine::physics() { return impl_->physics; }
AudioEngine& Engine::audio() { return impl_->audio; }
TaskScheduler& Engine::tasks() { return impl_->tasks; }
SceneManager& Engine::scenes() { return impl_->scenes; }

void Engine::main_loop() {
    using Clock = std::chrono::high_resolution_clock;
    auto last_time = Clock::now();

    while (running_) {
        auto current_time = Clock::now();
        delta_time_ = std::chrono::duration<double>(current_time - last_time).count();
        last_time = current_time;

        update(delta_time_);
        render();
    }
}

void Engine::update(double dt) {
    impl_->physics.step(static_cast<float>(dt));
    impl_->audio.update();

    if (impl_->scenes.has_active()) {
        impl_->scenes.active().update(dt);
    }
}

void Engine::render() {
    impl_->renderer.begin_frame();

    if (config_.enable_debug_ui && impl_->debug_ui) {
        impl_->debug_ui->begin_frame();
        impl_->debug_ui->show_stats();
        impl_->debug_ui->end_frame();
    }

    impl_->renderer.end_frame();
}

} // namespace miraeboy

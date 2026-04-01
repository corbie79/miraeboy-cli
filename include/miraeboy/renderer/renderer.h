#pragma once

#include <webgpu.h>
#include <glm/glm.hpp>
#include <memory>
#include <string>

namespace miraeboy {

struct RenderConfig {
    uint32_t width = 1280;
    uint32_t height = 720;
    bool vsync = true;
};

class Renderer {
public:
    explicit Renderer(const RenderConfig& config = {});
    ~Renderer();

    Renderer(const Renderer&) = delete;
    Renderer& operator=(const Renderer&) = delete;

    bool initialize(void* native_window);
    void begin_frame();
    void end_frame();
    void resize(uint32_t width, uint32_t height);
    void shutdown();

    WGPUDevice device() const { return device_; }
    WGPUQueue queue() const { return queue_; }
    WGPUTextureFormat surface_format() const { return surface_format_; }

    uint32_t width() const { return config_.width; }
    uint32_t height() const { return config_.height; }

private:
    RenderConfig config_;

    WGPUInstance instance_ = nullptr;
    WGPUAdapter adapter_ = nullptr;
    WGPUDevice device_ = nullptr;
    WGPUQueue queue_ = nullptr;
    WGPUSurface surface_ = nullptr;
    WGPUTextureFormat surface_format_ = WGPUTextureFormat_BGRA8Unorm;
};

} // namespace miraeboy

#pragma once

#include <webgpu/webgpu_cpp.h>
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

    wgpu::Device& device();
    wgpu::Queue& queue();
    wgpu::TextureFormat surface_format() const;

    uint32_t width() const { return config_.width; }
    uint32_t height() const { return config_.height; }

private:
    RenderConfig config_;

    wgpu::Instance instance_;
    wgpu::Adapter adapter_;
    wgpu::Device device_;
    wgpu::Queue queue_;
    wgpu::Surface surface_;
    wgpu::TextureFormat surface_format_ = wgpu::TextureFormat::BGRA8Unorm;
};

} // namespace miraeboy

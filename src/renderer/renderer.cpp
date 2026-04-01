#include "miraeboy/renderer/renderer.h"
#include "miraeboy/core/log.h"

#include <dawn/native/DawnNative.h>

namespace miraeboy {

Renderer::Renderer(const RenderConfig& config) : config_(config) {}

Renderer::~Renderer() {
    shutdown();
}

bool Renderer::initialize(void* native_window) {
    log::renderer().info("Initializing WebGPU renderer ({}x{})", config_.width, config_.height);

    // Create WebGPU instance
    wgpu::InstanceDescriptor instance_desc{};
    instance_ = wgpu::CreateInstance(&instance_desc);
    if (!instance_) {
        log::renderer().error("Failed to create WebGPU instance");
        return false;
    }

    // Request adapter
    wgpu::RequestAdapterOptions adapter_opts{};
    adapter_opts.powerPreference = wgpu::PowerPreference::HighPerformance;

    wgpu::Adapter adapter;
    instance_.RequestAdapter(
        &adapter_opts,
        wgpu::CallbackMode::WaitAnyOnly,
        [&](wgpu::RequestAdapterStatus status, wgpu::Adapter result, wgpu::StringView message) {
            if (status == wgpu::RequestAdapterStatus::Success) {
                adapter = std::move(result);
            } else {
                log::renderer().error("Adapter request failed: {}", std::string(message));
            }
        });

    if (!adapter) {
        log::renderer().error("Failed to get WebGPU adapter");
        return false;
    }
    adapter_ = adapter;

    // Request device
    wgpu::DeviceDescriptor device_desc{};
    device_desc.label = "Miraeboy Device";

    wgpu::Device device;
    adapter_.RequestDevice(
        &device_desc,
        wgpu::CallbackMode::WaitAnyOnly,
        [&](wgpu::RequestDeviceStatus status, wgpu::Device result, wgpu::StringView message) {
            if (status == wgpu::RequestDeviceStatus::Success) {
                device = std::move(result);
            } else {
                log::renderer().error("Device request failed: {}", std::string(message));
            }
        });

    if (!device) {
        log::renderer().error("Failed to get WebGPU device");
        return false;
    }
    device_ = device;
    queue_ = device_.GetQueue();

    // Set error callback
    device_.SetUncapturedErrorCallback(
        [](const wgpu::Device&, wgpu::ErrorType type, wgpu::StringView message) {
            log::renderer().error("WebGPU error ({}): {}", static_cast<int>(type), std::string(message));
        });

    log::renderer().info("WebGPU renderer initialized successfully");
    return true;
}

void Renderer::begin_frame() {
    // Get current surface texture and create render pass
}

void Renderer::end_frame() {
    // Submit command buffer and present
}

void Renderer::resize(uint32_t width, uint32_t height) {
    config_.width = width;
    config_.height = height;

    if (surface_) {
        wgpu::SurfaceConfiguration surface_config{};
        surface_config.device = device_;
        surface_config.format = surface_format_;
        surface_config.width = width;
        surface_config.height = height;
        surface_config.presentMode = config_.vsync
            ? wgpu::PresentMode::Fifo
            : wgpu::PresentMode::Mailbox;
        surface_.Configure(&surface_config);
    }

    log::renderer().info("Renderer resized to {}x{}", width, height);
}

void Renderer::shutdown() {
    device_ = nullptr;
    adapter_ = nullptr;
    surface_ = nullptr;
    instance_ = nullptr;
}

wgpu::Device& Renderer::device() { return device_; }
wgpu::Queue& Renderer::queue() { return queue_; }
wgpu::TextureFormat Renderer::surface_format() const { return surface_format_; }

} // namespace miraeboy

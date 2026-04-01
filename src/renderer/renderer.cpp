#include "miraeboy/renderer/renderer.h"
#include "miraeboy/core/log.h"

#include <webgpu.h>
#include <cassert>

namespace miraeboy {

Renderer::Renderer(const RenderConfig& config) : config_(config) {}

Renderer::~Renderer() {
    shutdown();
}

// Callback helpers for async wgpu-native calls
static WGPUAdapter s_adapter = nullptr;
static WGPUDevice s_device = nullptr;
static bool s_request_done = false;

static void on_adapter_request(WGPURequestAdapterStatus status,
    WGPUAdapter adapter, WGPUStringView message, void* /*userdata*/) {
    if (status == WGPURequestAdapterStatus_Success) {
        s_adapter = adapter;
    } else {
        log::renderer().error("Adapter request failed: {}", std::string(message.data, message.length));
    }
    s_request_done = true;
}

static void on_device_request(WGPURequestDeviceStatus status,
    WGPUDevice device, WGPUStringView message, void* /*userdata*/) {
    if (status == WGPURequestDeviceStatus_Success) {
        s_device = device;
    } else {
        log::renderer().error("Device request failed: {}", std::string(message.data, message.length));
    }
    s_request_done = true;
}

static void on_device_error(const WGPUDevice* /*device*/, WGPUErrorType type,
    WGPUStringView message, void* /*userdata1*/, void* /*userdata2*/) {
    log::renderer().error("WebGPU error ({}): {}", static_cast<int>(type),
        std::string(message.data, message.length));
}

bool Renderer::initialize(void* native_window) {
    log::renderer().info("Initializing WebGPU renderer via wgpu-native ({}x{})",
        config_.width, config_.height);

    // Create instance
    WGPUInstanceDescriptor instance_desc{};
    instance_desc.nextInChain = nullptr;
    instance_ = wgpuCreateInstance(&instance_desc);
    if (!instance_) {
        log::renderer().error("Failed to create WebGPU instance");
        return false;
    }

    // Request adapter
    WGPURequestAdapterOptions adapter_opts{};
    adapter_opts.powerPreference = WGPUPowerPreference_HighPerformance;

    WGPURequestAdapterCallbackInfo adapter_cb{};
    adapter_cb.mode = WGPUCallbackMode_WaitAnyOnly;
    adapter_cb.callback = on_adapter_request;

    s_request_done = false;
    WGPUFuture adapter_future = wgpuInstanceRequestAdapter(instance_, &adapter_opts, adapter_cb);

    WGPUFutureWaitInfo wait_info{};
    wait_info.future = adapter_future;
    wgpuInstanceWaitAny(instance_, 1, &wait_info, UINT64_MAX);

    if (!s_adapter) {
        log::renderer().error("Failed to get WebGPU adapter");
        return false;
    }
    adapter_ = s_adapter;

    // Request device
    WGPUDeviceDescriptor device_desc{};
    device_desc.label = {"Miraeboy Device", WGPU_STRLEN};
    device_desc.uncapturedErrorCallbackInfo2.callback = on_device_error;

    WGPURequestDeviceCallbackInfo device_cb{};
    device_cb.mode = WGPUCallbackMode_WaitAnyOnly;
    device_cb.callback = on_device_request;

    s_request_done = false;
    WGPUFuture device_future = wgpuAdapterRequestDevice(adapter_, &device_desc, device_cb);

    wait_info.future = device_future;
    wgpuInstanceWaitAny(instance_, 1, &wait_info, UINT64_MAX);

    if (!s_device) {
        log::renderer().error("Failed to get WebGPU device");
        return false;
    }
    device_ = s_device;
    queue_ = wgpuDeviceGetQueue(device_);

    log::renderer().info("WebGPU renderer initialized successfully (wgpu-native)");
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
        WGPUSurfaceConfiguration surface_config{};
        surface_config.device = device_;
        surface_config.format = surface_format_;
        surface_config.width = width;
        surface_config.height = height;
        surface_config.presentMode = config_.vsync
            ? WGPUPresentMode_Fifo
            : WGPUPresentMode_Mailbox;
        wgpuSurfaceConfigure(surface_, &surface_config);
    }

    log::renderer().info("Renderer resized to {}x{}", width, height);
}

void Renderer::shutdown() {
    if (queue_) { wgpuQueueRelease(queue_); queue_ = nullptr; }
    if (device_) { wgpuDeviceRelease(device_); device_ = nullptr; }
    if (surface_) { wgpuSurfaceRelease(surface_); surface_ = nullptr; }
    if (adapter_) { wgpuAdapterRelease(adapter_); adapter_ = nullptr; }
    if (instance_) { wgpuInstanceRelease(instance_); instance_ = nullptr; }
}

} // namespace miraeboy

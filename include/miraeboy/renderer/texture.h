#pragma once

#include <webgpu.h>
#include <string>
#include <memory>

namespace miraeboy {

class Renderer;

class Texture {
public:
    ~Texture();

    static std::unique_ptr<Texture> load_from_file(Renderer& renderer, const std::string& path);
    static std::unique_ptr<Texture> load_ktx(Renderer& renderer, const std::string& path);

    WGPUTextureView view() const { return view_; }
    WGPUSampler sampler() const { return sampler_; }
    uint32_t width() const { return width_; }
    uint32_t height() const { return height_; }

private:
    Texture() = default;

    WGPUTexture texture_ = nullptr;
    WGPUTextureView view_ = nullptr;
    WGPUSampler sampler_ = nullptr;
    uint32_t width_ = 0;
    uint32_t height_ = 0;
};

} // namespace miraeboy

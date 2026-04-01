#pragma once

#include <webgpu/webgpu_cpp.h>
#include <string>
#include <memory>

namespace miraeboy {

class Renderer;

class Texture {
public:
    ~Texture();

    static std::unique_ptr<Texture> load_from_file(Renderer& renderer, const std::string& path);
    static std::unique_ptr<Texture> load_ktx(Renderer& renderer, const std::string& path);

    wgpu::TextureView view() const { return view_; }
    wgpu::Sampler sampler() const { return sampler_; }
    uint32_t width() const { return width_; }
    uint32_t height() const { return height_; }

private:
    Texture() = default;

    wgpu::Texture texture_;
    wgpu::TextureView view_;
    wgpu::Sampler sampler_;
    uint32_t width_ = 0;
    uint32_t height_ = 0;
};

} // namespace miraeboy

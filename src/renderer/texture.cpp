#include "miraeboy/renderer/texture.h"
#include "miraeboy/renderer/renderer.h"
#include "miraeboy/core/log.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include <ktx.h>

namespace miraeboy {

Texture::~Texture() {
    if (sampler_) wgpuSamplerRelease(sampler_);
    if (view_) wgpuTextureViewRelease(view_);
    if (texture_) wgpuTextureRelease(texture_);
}

std::unique_ptr<Texture> Texture::load_from_file(Renderer& renderer, const std::string& path) {
    int width, height, channels;
    stbi_uc* pixels = stbi_load(path.c_str(), &width, &height, &channels, STBI_rgb_alpha);
    if (!pixels) {
        log::renderer().error("Failed to load image: {}", path);
        return nullptr;
    }

    auto texture = std::unique_ptr<Texture>(new Texture());
    texture->width_ = static_cast<uint32_t>(width);
    texture->height_ = static_cast<uint32_t>(height);

    // Create GPU texture
    WGPUTextureDescriptor tex_desc{};
    tex_desc.label = {path.c_str(), path.size()};
    tex_desc.size = {texture->width_, texture->height_, 1};
    tex_desc.format = WGPUTextureFormat_RGBA8Unorm;
    tex_desc.usage = WGPUTextureUsage_TextureBinding | WGPUTextureUsage_CopyDst;
    tex_desc.mipLevelCount = 1;
    tex_desc.dimension = WGPUTextureDimension_2D;
    tex_desc.sampleCount = 1;
    texture->texture_ = wgpuDeviceCreateTexture(renderer.device(), &tex_desc);

    // Upload data
    WGPUTexelCopyTextureInfo dest{};
    dest.texture = texture->texture_;
    WGPUTexelCopyBufferLayout layout{};
    layout.bytesPerRow = 4 * texture->width_;
    layout.rowsPerImage = texture->height_;
    WGPUExtent3D size{texture->width_, texture->height_, 1};

    wgpuQueueWriteTexture(renderer.queue(), &dest, pixels,
        4 * width * height, &layout, &size);
    stbi_image_free(pixels);

    // Create view
    WGPUTextureViewDescriptor view_desc{};
    texture->view_ = wgpuTextureCreateView(texture->texture_, &view_desc);

    // Create sampler
    WGPUSamplerDescriptor sampler_desc{};
    sampler_desc.magFilter = WGPUFilterMode_Linear;
    sampler_desc.minFilter = WGPUFilterMode_Linear;
    sampler_desc.mipmapFilter = WGPUMipmapFilterMode_Linear;
    sampler_desc.addressModeU = WGPUAddressMode_Repeat;
    sampler_desc.addressModeV = WGPUAddressMode_Repeat;
    sampler_desc.addressModeW = WGPUAddressMode_Repeat;
    texture->sampler_ = wgpuDeviceCreateSampler(renderer.device(), &sampler_desc);

    log::renderer().info("Loaded texture: {} ({}x{})", path, width, height);
    return texture;
}

std::unique_ptr<Texture> Texture::load_ktx(Renderer& renderer, const std::string& path) {
    ktxTexture2* ktx_texture = nullptr;
    KTX_error_code result = ktxTexture2_CreateFromNamedFile(
        path.c_str(), KTX_TEXTURE_CREATE_LOAD_IMAGE_DATA_BIT, &ktx_texture);

    if (result != KTX_SUCCESS) {
        log::renderer().error("Failed to load KTX texture: {}", path);
        return nullptr;
    }

    auto texture = std::unique_ptr<Texture>(new Texture());
    texture->width_ = ktx_texture->baseWidth;
    texture->height_ = ktx_texture->baseHeight;

    // Determine format (ASTC support)
    WGPUTextureFormat format = WGPUTextureFormat_RGBA8Unorm;
    if (ktxTexture2_NeedsTranscoding(ktx_texture)) {
        ktxTexture2_TranscodeBasis(ktx_texture, KTX_TTF_ASTC_4x4_RGBA, 0);
        format = WGPUTextureFormat_ASTC4x4Unorm;
    }

    WGPUTextureDescriptor tex_desc{};
    tex_desc.label = {path.c_str(), path.size()};
    tex_desc.size = {texture->width_, texture->height_, 1};
    tex_desc.format = format;
    tex_desc.usage = WGPUTextureUsage_TextureBinding | WGPUTextureUsage_CopyDst;
    tex_desc.mipLevelCount = ktx_texture->numLevels;
    tex_desc.dimension = WGPUTextureDimension_2D;
    tex_desc.sampleCount = 1;
    texture->texture_ = wgpuDeviceCreateTexture(renderer.device(), &tex_desc);

    // Upload mip levels
    for (uint32_t level = 0; level < ktx_texture->numLevels; ++level) {
        size_t offset;
        ktxTexture2_GetImageOffset(ktx_texture, level, 0, 0, &offset);
        size_t data_size = ktxTexture2_GetImageSize(ktx_texture, level);

        uint32_t mip_width = std::max(1u, texture->width_ >> level);
        uint32_t mip_height = std::max(1u, texture->height_ >> level);

        WGPUTexelCopyTextureInfo dest{};
        dest.texture = texture->texture_;
        dest.mipLevel = level;
        WGPUTexelCopyBufferLayout layout{};
        layout.bytesPerRow = 4 * mip_width;
        layout.rowsPerImage = mip_height;
        WGPUExtent3D extent{mip_width, mip_height, 1};

        wgpuQueueWriteTexture(renderer.queue(),
            &dest, ktx_texture->pData + offset, data_size, &layout, &extent);
    }

    ktxTexture_Destroy(ktxTexture(ktx_texture));

    WGPUTextureViewDescriptor view_desc{};
    texture->view_ = wgpuTextureCreateView(texture->texture_, &view_desc);

    WGPUSamplerDescriptor sampler_desc{};
    sampler_desc.magFilter = WGPUFilterMode_Linear;
    sampler_desc.minFilter = WGPUFilterMode_Linear;
    sampler_desc.mipmapFilter = WGPUMipmapFilterMode_Linear;
    texture->sampler_ = wgpuDeviceCreateSampler(renderer.device(), &sampler_desc);

    log::renderer().info("Loaded KTX texture: {} ({}x{}, {} mips)", path,
        texture->width_, texture->height_, ktx_texture->numLevels);
    return texture;
}

} // namespace miraeboy

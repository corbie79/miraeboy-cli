#include "miraeboy/renderer/texture.h"
#include "miraeboy/renderer/renderer.h"
#include "miraeboy/core/log.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include <ktx.h>

namespace miraeboy {

Texture::~Texture() {
    // RAII handled by wgpu::* destructors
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
    wgpu::TextureDescriptor tex_desc{};
    tex_desc.label = path.c_str();
    tex_desc.size = {texture->width_, texture->height_, 1};
    tex_desc.format = wgpu::TextureFormat::RGBA8Unorm;
    tex_desc.usage = wgpu::TextureUsage::TextureBinding | wgpu::TextureUsage::CopyDst;
    tex_desc.mipLevelCount = 1;
    texture->texture_ = renderer.device().CreateTexture(&tex_desc);

    // Upload data
    wgpu::ImageCopyTexture dest{};
    dest.texture = texture->texture_;
    wgpu::TextureDataLayout layout{};
    layout.bytesPerRow = 4 * texture->width_;
    layout.rowsPerImage = texture->height_;
    wgpu::Extent3D size{texture->width_, texture->height_, 1};

    renderer.queue().WriteTexture(&dest, pixels, 4 * width * height, &layout, &size);
    stbi_image_free(pixels);

    // Create view and sampler
    texture->view_ = texture->texture_.CreateView();

    wgpu::SamplerDescriptor sampler_desc{};
    sampler_desc.magFilter = wgpu::FilterMode::Linear;
    sampler_desc.minFilter = wgpu::FilterMode::Linear;
    sampler_desc.mipmapFilter = wgpu::MipmapFilterMode::Linear;
    sampler_desc.addressModeU = wgpu::AddressMode::Repeat;
    sampler_desc.addressModeV = wgpu::AddressMode::Repeat;
    texture->sampler_ = renderer.device().CreateSampler(&sampler_desc);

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
    wgpu::TextureFormat format = wgpu::TextureFormat::RGBA8Unorm;
    if (ktxTexture2_NeedsTranscoding(ktx_texture)) {
        ktxTexture2_TranscodeBasis(ktx_texture, KTX_TTF_ASTC_4x4_RGBA, 0);
        format = wgpu::TextureFormat::ASTC4x4Unorm;
    }

    wgpu::TextureDescriptor tex_desc{};
    tex_desc.label = path.c_str();
    tex_desc.size = {texture->width_, texture->height_, 1};
    tex_desc.format = format;
    tex_desc.usage = wgpu::TextureUsage::TextureBinding | wgpu::TextureUsage::CopyDst;
    tex_desc.mipLevelCount = ktx_texture->numLevels;
    texture->texture_ = renderer.device().CreateTexture(&tex_desc);

    // Upload mip levels
    for (uint32_t level = 0; level < ktx_texture->numLevels; ++level) {
        size_t offset;
        ktxTexture2_GetImageOffset(ktx_texture, level, 0, 0, &offset);
        size_t size = ktxTexture2_GetImageSize(ktx_texture, level);

        uint32_t mip_width = std::max(1u, texture->width_ >> level);
        uint32_t mip_height = std::max(1u, texture->height_ >> level);

        wgpu::ImageCopyTexture dest{};
        dest.texture = texture->texture_;
        dest.mipLevel = level;
        wgpu::TextureDataLayout layout{};
        layout.bytesPerRow = 4 * mip_width; // Simplified, ASTC block size may differ
        layout.rowsPerImage = mip_height;
        wgpu::Extent3D extent{mip_width, mip_height, 1};

        renderer.queue().WriteTexture(
            &dest, ktx_texture->pData + offset, size, &layout, &extent);
    }

    ktxTexture_Destroy(ktxTexture(ktx_texture));

    texture->view_ = texture->texture_.CreateView();

    wgpu::SamplerDescriptor sampler_desc{};
    sampler_desc.magFilter = wgpu::FilterMode::Linear;
    sampler_desc.minFilter = wgpu::FilterMode::Linear;
    sampler_desc.mipmapFilter = wgpu::MipmapFilterMode::Linear;
    texture->sampler_ = renderer.device().CreateSampler(&sampler_desc);

    log::renderer().info("Loaded KTX texture: {} ({}x{}, {} mips)", path,
        texture->width_, texture->height_, ktx_texture->numLevels);
    return texture;
}

} // namespace miraeboy

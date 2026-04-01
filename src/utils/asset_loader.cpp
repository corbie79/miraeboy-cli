#include "miraeboy/utils/asset_loader.h"
#include "miraeboy/core/log.h"

#include <fstream>
#include <filesystem>

namespace miraeboy {

std::string AssetLoader::asset_root_ = "assets";

std::vector<uint8_t> AssetLoader::read_file(const std::string& path) {
    auto full_path = resolve_path(path);
    std::ifstream file(full_path, std::ios::binary | std::ios::ate);
    if (!file) {
        MB_LOG_ERROR("Failed to open file: {}", full_path);
        return {};
    }

    auto size = file.tellg();
    file.seekg(0, std::ios::beg);

    std::vector<uint8_t> data(static_cast<size_t>(size));
    file.read(reinterpret_cast<char*>(data.data()), size);
    return data;
}

std::optional<nlohmann::json> AssetLoader::read_json(const std::string& path) {
    auto full_path = resolve_path(path);
    std::ifstream file(full_path);
    if (!file) {
        MB_LOG_ERROR("Failed to open JSON file: {}", full_path);
        return std::nullopt;
    }

    try {
        nlohmann::json j;
        file >> j;
        return j;
    } catch (const nlohmann::json::parse_error& e) {
        MB_LOG_ERROR("JSON parse error in {}: {}", full_path, e.what());
        return std::nullopt;
    }
}

bool AssetLoader::write_json(const std::string& path, const nlohmann::json& data) {
    auto full_path = resolve_path(path);
    std::filesystem::create_directories(std::filesystem::path(full_path).parent_path());

    std::ofstream file(full_path);
    if (!file) {
        MB_LOG_ERROR("Failed to write JSON file: {}", full_path);
        return false;
    }

    file << data.dump(2);
    return true;
}

std::string AssetLoader::resolve_path(const std::string& relative_path) {
    return (std::filesystem::path(asset_root_) / relative_path).string();
}

void AssetLoader::set_asset_root(const std::string& root) {
    asset_root_ = root;
    MB_LOG_INFO("Asset root set to: {}", root);
}

const std::string& AssetLoader::asset_root() {
    return asset_root_;
}

} // namespace miraeboy

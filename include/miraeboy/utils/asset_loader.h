#pragma once

#include <nlohmann/json.hpp>
#include <string>
#include <vector>
#include <optional>

namespace miraeboy {

class AssetLoader {
public:
    static std::vector<uint8_t> read_file(const std::string& path);
    static std::optional<nlohmann::json> read_json(const std::string& path);
    static bool write_json(const std::string& path, const nlohmann::json& data);
    static std::string resolve_path(const std::string& relative_path);

    static void set_asset_root(const std::string& root);
    static const std::string& asset_root();

private:
    static std::string asset_root_;
};

} // namespace miraeboy

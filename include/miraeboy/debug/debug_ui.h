#pragma once

#include <functional>
#include <string>
#include <vector>

namespace miraeboy {

class Renderer;
class Engine;

class DebugUI {
public:
    explicit DebugUI(Engine& engine);
    ~DebugUI();

    DebugUI(const DebugUI&) = delete;
    DebugUI& operator=(const DebugUI&) = delete;

    bool initialize(Renderer& renderer);
    void begin_frame();
    void end_frame();
    void shutdown();

    void show_stats(bool* open = nullptr);
    void show_scene_hierarchy(bool* open = nullptr);
    void show_inspector(bool* open = nullptr);
    void show_console(bool* open = nullptr);

    using PanelCallback = std::function<void()>;
    void register_panel(const std::string& name, PanelCallback callback);

    bool wants_input() const;

private:
    Engine& engine_;
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace miraeboy

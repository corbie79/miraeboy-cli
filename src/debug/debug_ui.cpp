#include "miraeboy/debug/debug_ui.h"
#include "miraeboy/core/engine.h"
#include "miraeboy/renderer/renderer.h"
#include "miraeboy/core/log.h"

#include <imgui.h>

namespace miraeboy {

struct DebugUI::Impl {
    bool show_stats_window = true;
    bool show_scene_hierarchy_window = false;
    bool show_inspector_window = false;
    bool show_console_window = false;

    std::vector<std::pair<std::string, PanelCallback>> custom_panels;

    // Performance stats
    float fps_history[120] = {};
    int fps_index = 0;
};

DebugUI::DebugUI(Engine& engine) : engine_(engine), impl_(std::make_unique<Impl>()) {}

DebugUI::~DebugUI() {
    shutdown();
}

bool DebugUI::initialize(Renderer& renderer) {
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;

    ImGui::StyleColorsDark();

    // TODO: Initialize ImGui WebGPU backend with renderer device
    MB_LOG_INFO("Debug UI initialized");
    return true;
}

void DebugUI::begin_frame() {
    ImGui::NewFrame();

    // Create dockspace
    ImGui::DockSpaceOverViewport(0, ImGui::GetMainViewport(), ImGuiDockNodeFlags_PassthruCentralNode);
}

void DebugUI::end_frame() {
    // Draw custom panels
    for (auto& [name, callback] : impl_->custom_panels) {
        callback();
    }

    ImGui::Render();
    // TODO: Submit ImGui draw data to WebGPU
}

void DebugUI::shutdown() {
    ImGui::DestroyContext();
}

void DebugUI::show_stats(bool* open) {
    if (open && !*open) return;

    ImGui::Begin("Performance", open);

    float fps = 1.0f / static_cast<float>(engine_.delta_time());
    impl_->fps_history[impl_->fps_index] = fps;
    impl_->fps_index = (impl_->fps_index + 1) % 120;

    ImGui::Text("FPS: %.1f", fps);
    ImGui::Text("Frame Time: %.3f ms", engine_.delta_time() * 1000.0);
    ImGui::PlotLines("FPS", impl_->fps_history, 120, impl_->fps_index, nullptr, 0.0f, 120.0f, ImVec2(0, 80));
    ImGui::Separator();
    ImGui::Text("Task Threads: %u", engine_.tasks().thread_count());

    ImGui::End();
}

void DebugUI::show_scene_hierarchy(bool* open) {
    if (open && !*open) return;

    ImGui::Begin("Scene Hierarchy", open);

    if (engine_.scenes().has_active()) {
        auto& scene = engine_.scenes().active();
        ImGui::Text("Scene: %s", scene.name().c_str());
        ImGui::Separator();

        // TODO: iterate entities and display tree
        ImGui::TextDisabled("(entity list)");
    } else {
        ImGui::TextDisabled("No active scene");
    }

    ImGui::End();
}

void DebugUI::show_inspector(bool* open) {
    if (open && !*open) return;

    ImGui::Begin("Inspector", open);
    ImGui::TextDisabled("Select an entity to inspect");
    ImGui::End();
}

void DebugUI::show_console(bool* open) {
    if (open && !*open) return;

    ImGui::Begin("Console", open);
    ImGui::TextDisabled("Console output here");
    ImGui::End();
}

void DebugUI::register_panel(const std::string& name, PanelCallback callback) {
    impl_->custom_panels.emplace_back(name, std::move(callback));
}

bool DebugUI::wants_input() const {
    return ImGui::GetIO().WantCaptureMouse || ImGui::GetIO().WantCaptureKeyboard;
}

} // namespace miraeboy

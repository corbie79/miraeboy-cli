#pragma once

#include <entt/entt.hpp>
#include <string>

namespace miraeboy {

class Scene {
public:
    explicit Scene(const std::string& name = "Untitled");
    ~Scene();

    entt::entity create_entity(const std::string& name = "");
    void destroy_entity(entt::entity entity);

    template <typename T, typename... Args>
    T& add_component(entt::entity entity, Args&&... args) {
        return registry_.emplace<T>(entity, std::forward<Args>(args)...);
    }

    template <typename T>
    T& get_component(entt::entity entity) {
        return registry_.get<T>(entity);
    }

    template <typename T>
    bool has_component(entt::entity entity) const {
        return registry_.all_of<T>(entity);
    }

    template <typename T>
    void remove_component(entt::entity entity) {
        registry_.remove<T>(entity);
    }

    template <typename... Components>
    auto view() {
        return registry_.view<Components...>();
    }

    entt::registry& registry() { return registry_; }
    const std::string& name() const { return name_; }

    void update(double dt);

private:
    std::string name_;
    entt::registry registry_;
};

class SceneManager {
public:
    Scene& create_scene(const std::string& name);
    void set_active(const std::string& name);
    Scene& active();
    bool has_active() const { return active_scene_ != nullptr; }

private:
    std::unordered_map<std::string, std::unique_ptr<Scene>> scenes_;
    Scene* active_scene_ = nullptr;
};

} // namespace miraeboy

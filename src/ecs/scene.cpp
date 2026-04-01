#include "miraeboy/ecs/scene.h"
#include "miraeboy/ecs/components.h"
#include "miraeboy/core/log.h"

namespace miraeboy {

Scene::Scene(const std::string& name) : name_(name) {}

Scene::~Scene() = default;

entt::entity Scene::create_entity(const std::string& name) {
    auto entity = registry_.create();
    if (!name.empty()) {
        registry_.emplace<TagComponent>(entity, name);
    }
    registry_.emplace<TransformComponent>(entity);
    return entity;
}

void Scene::destroy_entity(entt::entity entity) {
    registry_.destroy(entity);
}

void Scene::update(double /*dt*/) {
    // Systems run here — users can extend via custom systems
}

// ─── Components ───

glm::mat4 TransformComponent::matrix() const {
    glm::mat4 t = glm::translate(glm::mat4(1.0f), position);
    glm::mat4 r = glm::mat4_cast(rotation);
    glm::mat4 s = glm::scale(glm::mat4(1.0f), scale);
    return t * r * s;
}

glm::mat4 CameraComponent::projection(float aspect) const {
    return glm::perspective(glm::radians(fov), aspect, near_plane, far_plane);
}

// ─── SceneManager ───

Scene& SceneManager::create_scene(const std::string& name) {
    auto [it, inserted] = scenes_.emplace(name, std::make_unique<Scene>(name));
    if (!inserted) {
        MB_LOG_WARN("Scene '{}' already exists, returning existing", name);
    }
    return *it->second;
}

void SceneManager::set_active(const std::string& name) {
    auto it = scenes_.find(name);
    if (it != scenes_.end()) {
        active_scene_ = it->second.get();
        MB_LOG_INFO("Active scene set to '{}'", name);
    } else {
        MB_LOG_ERROR("Scene '{}' not found", name);
    }
}

Scene& SceneManager::active() {
    return *active_scene_;
}

} // namespace miraeboy

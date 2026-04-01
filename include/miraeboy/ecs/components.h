#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <string>

namespace miraeboy {

struct TagComponent {
    std::string name;
};

struct TransformComponent {
    glm::vec3 position{0.0f};
    glm::quat rotation{1.0f, 0.0f, 0.0f, 0.0f};
    glm::vec3 scale{1.0f};

    glm::mat4 matrix() const;
};

struct MeshComponent {
    uint32_t mesh_id = 0;
    uint32_t material_id = 0;
    bool visible = true;
};

struct CameraComponent {
    float fov = 60.0f;
    float near_plane = 0.1f;
    float far_plane = 1000.0f;
    bool is_primary = false;

    glm::mat4 projection(float aspect) const;
};

struct RigidBodyComponent {
    enum class Type { Static, Dynamic, Kinematic };
    Type type = Type::Dynamic;
    float mass = 1.0f;
    float restitution = 0.3f;
    float friction = 0.5f;
};

struct ColliderComponent {
    enum class Shape { Box, Sphere, Capsule, Mesh };
    Shape shape = Shape::Box;
    glm::vec3 half_extents{0.5f};
    float radius = 0.5f;
    float height = 1.0f;
};

struct AudioSourceComponent {
    std::string clip_path;
    float volume = 1.0f;
    float pitch = 1.0f;
    bool loop = false;
    bool spatial = true;
    float max_distance = 50.0f;
};

struct PointLightComponent {
    glm::vec3 color{1.0f};
    float intensity = 1.0f;
    float range = 10.0f;
};

struct DirectionalLightComponent {
    glm::vec3 color{1.0f};
    float intensity = 1.0f;
    glm::vec3 direction{0.0f, -1.0f, 0.0f};
};

} // namespace miraeboy

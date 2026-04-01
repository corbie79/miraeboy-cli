#pragma once

#include <Jolt/Jolt.h>
#include <Jolt/Physics/PhysicsSystem.h>
#include <glm/glm.hpp>
#include <memory>

namespace miraeboy {

class PhysicsWorld {
public:
    PhysicsWorld();
    ~PhysicsWorld();

    PhysicsWorld(const PhysicsWorld&) = delete;
    PhysicsWorld& operator=(const PhysicsWorld&) = delete;

    bool initialize();
    void step(float dt);
    void shutdown();

    void set_gravity(const glm::vec3& gravity);
    glm::vec3 gravity() const;

    JPH::PhysicsSystem& system() { return *physics_system_; }

    struct RaycastResult {
        bool hit = false;
        glm::vec3 point{0.0f};
        glm::vec3 normal{0.0f};
        float distance = 0.0f;
    };

    RaycastResult raycast(const glm::vec3& origin, const glm::vec3& direction, float max_distance = 1000.0f) const;

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
    std::unique_ptr<JPH::PhysicsSystem> physics_system_;
};

} // namespace miraeboy

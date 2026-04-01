#include "miraeboy/physics/physics_world.h"
#include "miraeboy/core/log.h"

#include <Jolt/RegisterTypes.h>
#include <Jolt/Core/Factory.h>
#include <Jolt/Core/TempAllocator.h>
#include <Jolt/Core/JobSystemThreadPool.h>
#include <Jolt/Physics/PhysicsSettings.h>
#include <Jolt/Physics/Body/BodyCreationSettings.h>
#include <Jolt/Physics/Collision/Shape/BoxShape.h>
#include <Jolt/Physics/Collision/Shape/SphereShape.h>
#include <Jolt/Physics/Collision/RayCast.h>
#include <Jolt/Physics/Collision/CastResult.h>

namespace miraeboy {

// Jolt requires custom layer definitions
namespace layers {
    static constexpr JPH::ObjectLayer NON_MOVING = 0;
    static constexpr JPH::ObjectLayer MOVING = 1;
    static constexpr JPH::ObjectLayer NUM_LAYERS = 2;
}

class ObjectLayerPairFilterImpl : public JPH::ObjectLayerPairFilter {
public:
    bool ShouldCollide(JPH::ObjectLayer obj1, JPH::ObjectLayer obj2) const override {
        if (obj1 == layers::NON_MOVING && obj2 == layers::NON_MOVING)
            return false;
        return true;
    }
};

namespace broadphase {
    static constexpr JPH::BroadPhaseLayer NON_MOVING(0);
    static constexpr JPH::BroadPhaseLayer MOVING(1);
    static constexpr uint NUM_LAYERS = 2;
}

class BPLayerInterfaceImpl final : public JPH::BroadPhaseLayerInterface {
public:
    uint GetNumBroadPhaseLayers() const override { return broadphase::NUM_LAYERS; }

    JPH::BroadPhaseLayer GetBroadPhaseLayer(JPH::ObjectLayer layer) const override {
        if (layer == layers::NON_MOVING) return broadphase::NON_MOVING;
        return broadphase::MOVING;
    }
};

class ObjectVsBroadPhaseLayerFilterImpl : public JPH::ObjectVsBroadPhaseLayerFilter {
public:
    bool ShouldCollide(JPH::ObjectLayer layer, JPH::BroadPhaseLayer bp_layer) const override {
        if (layer == layers::NON_MOVING)
            return bp_layer == broadphase::MOVING;
        return true;
    }
};

struct PhysicsWorld::Impl {
    std::unique_ptr<JPH::TempAllocatorImpl> temp_allocator;
    std::unique_ptr<JPH::JobSystemThreadPool> job_system;
    BPLayerInterfaceImpl bp_layer_interface;
    ObjectVsBroadPhaseLayerFilterImpl object_vs_bp_filter;
    ObjectLayerPairFilterImpl object_layer_pair_filter;
};

PhysicsWorld::PhysicsWorld() : impl_(std::make_unique<Impl>()) {}

PhysicsWorld::~PhysicsWorld() {
    shutdown();
}

bool PhysicsWorld::initialize() {
    log::physics().info("Initializing Jolt Physics");

    JPH::RegisterDefaultAllocator();
    JPH::Factory::sInstance = new JPH::Factory();
    JPH::RegisterTypes();

    impl_->temp_allocator = std::make_unique<JPH::TempAllocatorImpl>(10 * 1024 * 1024);
    impl_->job_system = std::make_unique<JPH::JobSystemThreadPool>(
        JPH::cMaxPhysicsJobs, JPH::cMaxPhysicsBarriers,
        std::thread::hardware_concurrency() - 1);

    const uint max_bodies = 65536;
    const uint num_body_mutexes = 0; // auto
    const uint max_body_pairs = 65536;
    const uint max_contact_constraints = 10240;

    physics_system_ = std::make_unique<JPH::PhysicsSystem>();
    physics_system_->Init(
        max_bodies, num_body_mutexes, max_body_pairs, max_contact_constraints,
        impl_->bp_layer_interface, impl_->object_vs_bp_filter, impl_->object_layer_pair_filter);

    physics_system_->SetGravity(JPH::Vec3(0.0f, -9.81f, 0.0f));

    log::physics().info("Jolt Physics initialized");
    return true;
}

void PhysicsWorld::step(float dt) {
    if (!physics_system_) return;

    const int collision_steps = 1;
    physics_system_->Update(dt, collision_steps, impl_->temp_allocator.get(), impl_->job_system.get());
}

void PhysicsWorld::shutdown() {
    physics_system_.reset();

    if (JPH::Factory::sInstance) {
        JPH::UnregisterTypes();
        delete JPH::Factory::sInstance;
        JPH::Factory::sInstance = nullptr;
    }

    log::physics().info("Physics shutdown");
}

void PhysicsWorld::set_gravity(const glm::vec3& gravity) {
    if (physics_system_) {
        physics_system_->SetGravity(JPH::Vec3(gravity.x, gravity.y, gravity.z));
    }
}

glm::vec3 PhysicsWorld::gravity() const {
    if (physics_system_) {
        auto g = physics_system_->GetGravity();
        return {g.GetX(), g.GetY(), g.GetZ()};
    }
    return {0.0f, -9.81f, 0.0f};
}

PhysicsWorld::RaycastResult PhysicsWorld::raycast(
    const glm::vec3& origin, const glm::vec3& direction, float max_distance) const {

    RaycastResult result;
    if (!physics_system_) return result;

    JPH::RRayCast ray;
    ray.mOrigin = JPH::Vec3(origin.x, origin.y, origin.z);
    ray.mDirection = JPH::Vec3(direction.x, direction.y, direction.z) * max_distance;

    JPH::RayCastResult hit;
    if (physics_system_->GetNarrowPhaseQuery().CastRay(ray, hit)) {
        result.hit = true;
        auto point = ray.GetPointOnRay(hit.mFraction);
        result.point = {point.GetX(), point.GetY(), point.GetZ()};
        result.distance = hit.mFraction * max_distance;
    }

    return result;
}

} // namespace miraeboy

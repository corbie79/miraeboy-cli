#include <miraeboy/miraeboy.h>

int main() {
    miraeboy::EngineConfig config;
    config.window_title = "Hello Miraeboy";
    config.window_width = 1280;
    config.window_height = 720;

    miraeboy::Engine engine(config);

    if (!engine.initialize()) {
        MB_LOG_ERROR("Failed to initialize engine");
        return 1;
    }

    // Create a scene
    auto& scene = engine.scenes().create_scene("Main");
    engine.scenes().set_active("Main");

    // Create camera
    auto camera = scene.create_entity("Camera");
    auto& cam = scene.add_component<miraeboy::CameraComponent>(camera);
    cam.is_primary = true;
    auto& cam_transform = scene.get_component<miraeboy::TransformComponent>(camera);
    cam_transform.position = {0.0f, 5.0f, 10.0f};

    // Create a light
    auto light = scene.create_entity("Sun");
    scene.add_component<miraeboy::DirectionalLightComponent>(light);

    // Create a floor
    auto floor = scene.create_entity("Floor");
    auto& floor_transform = scene.get_component<miraeboy::TransformComponent>(floor);
    floor_transform.scale = {50.0f, 0.1f, 50.0f};
    auto& floor_rb = scene.add_component<miraeboy::RigidBodyComponent>(floor);
    floor_rb.type = miraeboy::RigidBodyComponent::Type::Static;
    scene.add_component<miraeboy::ColliderComponent>(floor);

    // Create a dynamic box
    auto box = scene.create_entity("Box");
    auto& box_transform = scene.get_component<miraeboy::TransformComponent>(box);
    box_transform.position = {0.0f, 10.0f, 0.0f};
    scene.add_component<miraeboy::RigidBodyComponent>(box);
    scene.add_component<miraeboy::ColliderComponent>(box);
    scene.add_component<miraeboy::MeshComponent>(box);

    MB_LOG_INFO("Scene created with {} entities", 4);

    engine.run();
    engine.shutdown();

    return 0;
}

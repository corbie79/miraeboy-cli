#ifdef MIRAEBOY_SCRIPTING_ENABLED

#include "miraeboy/scripting/script_engine.h"
#include "miraeboy/core/engine.h"
#include "miraeboy/core/log.h"
#include "miraeboy/ecs/scene.h"
#include "miraeboy/ecs/components.h"

namespace miraeboy {

ScriptEngine::ScriptEngine(Engine& engine) : engine_(engine) {}

ScriptEngine::~ScriptEngine() {
    shutdown();
}

bool ScriptEngine::initialize() {
    lua_.open_libraries(
        sol::lib::base, sol::lib::math, sol::lib::string,
        sol::lib::table, sol::lib::io, sol::lib::os);

    bind_engine_api();

    MB_LOG_INFO("Lua scripting engine initialized");
    return true;
}

void ScriptEngine::shutdown() {
    MB_LOG_INFO("Lua scripting engine shut down");
}

bool ScriptEngine::load_script(const std::string& path) {
    auto result = lua_.safe_script_file(path, sol::script_pass_on_error);
    if (!result.valid()) {
        sol::error err = result;
        MB_LOG_ERROR("Lua script error ({}): {}", path, err.what());
        return false;
    }
    return true;
}

bool ScriptEngine::execute(const std::string& code) {
    auto result = lua_.safe_script(code, sol::script_pass_on_error);
    if (!result.valid()) {
        sol::error err = result;
        MB_LOG_ERROR("Lua execution error: {}", err.what());
        return false;
    }
    return true;
}

void ScriptEngine::bind_engine_api() {
    // Vec3 binding
    auto vec3_type = lua_.new_usertype<glm::vec3>("Vec3",
        sol::constructors<glm::vec3(), glm::vec3(float, float, float)>(),
        "x", &glm::vec3::x,
        "y", &glm::vec3::y,
        "z", &glm::vec3::z);

    // Transform binding
    lua_.new_usertype<TransformComponent>("Transform",
        "position", &TransformComponent::position,
        "scale", &TransformComponent::scale);

    // Engine binding
    lua_.set_function("log_info", [](const std::string& msg) {
        MB_LOG_INFO("[Lua] {}", msg);
    });

    lua_.set_function("delta_time", [this]() {
        return engine_.delta_time();
    });
}

} // namespace miraeboy

#endif // MIRAEBOY_SCRIPTING_ENABLED

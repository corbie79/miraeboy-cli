#pragma once

#ifdef MIRAEBOY_SCRIPTING_ENABLED

#include <sol/sol.hpp>
#include <string>
#include <memory>

namespace miraeboy {

class Engine;

class ScriptEngine {
public:
    explicit ScriptEngine(Engine& engine);
    ~ScriptEngine();

    bool initialize();
    void shutdown();

    bool load_script(const std::string& path);
    bool execute(const std::string& code);

    void bind_engine_api();

    sol::state& lua() { return lua_; }

private:
    Engine& engine_;
    sol::state lua_;
};

} // namespace miraeboy

#endif // MIRAEBOY_SCRIPTING_ENABLED

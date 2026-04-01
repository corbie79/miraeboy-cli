#pragma once

#include <glm/glm.hpp>
#include <string>
#include <memory>
#include <cstdint>

namespace miraeboy {

using SoundHandle = uint32_t;
constexpr SoundHandle INVALID_SOUND = 0;

class AudioEngine {
public:
    AudioEngine();
    ~AudioEngine();

    AudioEngine(const AudioEngine&) = delete;
    AudioEngine& operator=(const AudioEngine&) = delete;

    bool initialize();
    void shutdown();
    void update();

    SoundHandle load_sound(const std::string& path);
    void unload_sound(SoundHandle handle);

    SoundHandle play(SoundHandle sound, float volume = 1.0f, bool loop = false);
    void stop(SoundHandle handle);
    void pause(SoundHandle handle);
    void resume(SoundHandle handle);

    void set_volume(SoundHandle handle, float volume);
    void set_pitch(SoundHandle handle, float pitch);
    void set_position(SoundHandle handle, const glm::vec3& position);

    void set_listener_position(const glm::vec3& position);
    void set_listener_orientation(const glm::vec3& forward, const glm::vec3& up);

    void set_master_volume(float volume);

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace miraeboy

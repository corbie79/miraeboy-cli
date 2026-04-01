#include "miraeboy/audio/audio_engine.h"
#include "miraeboy/core/log.h"

#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"

#include <unordered_map>
#include <atomic>

namespace miraeboy {

struct AudioEngine::Impl {
    ma_engine engine{};
    bool initialized = false;
    std::atomic<uint32_t> next_handle{1};
    std::unordered_map<SoundHandle, ma_sound*> sounds;
};

AudioEngine::AudioEngine() : impl_(std::make_unique<Impl>()) {}

AudioEngine::~AudioEngine() {
    shutdown();
}

bool AudioEngine::initialize() {
    log::audio().info("Initializing miniaudio engine");

    ma_engine_config config = ma_engine_config_init();
    config.listenerCount = 1;

    if (ma_engine_init(&config, &impl_->engine) != MA_SUCCESS) {
        log::audio().error("Failed to initialize miniaudio engine");
        return false;
    }

    impl_->initialized = true;
    log::audio().info("Audio engine initialized");
    return true;
}

void AudioEngine::shutdown() {
    if (!impl_->initialized) return;

    for (auto& [handle, sound] : impl_->sounds) {
        ma_sound_uninit(sound);
        delete sound;
    }
    impl_->sounds.clear();

    ma_engine_uninit(&impl_->engine);
    impl_->initialized = false;
    log::audio().info("Audio engine shut down");
}

void AudioEngine::update() {
    // miniaudio handles updates internally via its background thread
}

SoundHandle AudioEngine::load_sound(const std::string& path) {
    auto* sound = new ma_sound();
    if (ma_sound_init_from_file(&impl_->engine, path.c_str(),
            MA_SOUND_FLAG_DECODE, nullptr, nullptr, sound) != MA_SUCCESS) {
        log::audio().error("Failed to load sound: {}", path);
        delete sound;
        return INVALID_SOUND;
    }

    SoundHandle handle = impl_->next_handle++;
    impl_->sounds[handle] = sound;
    log::audio().info("Loaded sound: {} (handle={})", path, handle);
    return handle;
}

void AudioEngine::unload_sound(SoundHandle handle) {
    auto it = impl_->sounds.find(handle);
    if (it != impl_->sounds.end()) {
        ma_sound_uninit(it->second);
        delete it->second;
        impl_->sounds.erase(it);
    }
}

SoundHandle AudioEngine::play(SoundHandle sound, float volume, bool loop) {
    auto it = impl_->sounds.find(sound);
    if (it == impl_->sounds.end()) return INVALID_SOUND;

    ma_sound_set_volume(it->second, volume);
    ma_sound_set_looping(it->second, loop ? MA_TRUE : MA_FALSE);
    ma_sound_start(it->second);
    return sound;
}

void AudioEngine::stop(SoundHandle handle) {
    auto it = impl_->sounds.find(handle);
    if (it != impl_->sounds.end()) {
        ma_sound_stop(it->second);
    }
}

void AudioEngine::pause(SoundHandle handle) {
    stop(handle); // miniaudio stop = pause
}

void AudioEngine::resume(SoundHandle handle) {
    auto it = impl_->sounds.find(handle);
    if (it != impl_->sounds.end()) {
        ma_sound_start(it->second);
    }
}

void AudioEngine::set_volume(SoundHandle handle, float volume) {
    auto it = impl_->sounds.find(handle);
    if (it != impl_->sounds.end()) {
        ma_sound_set_volume(it->second, volume);
    }
}

void AudioEngine::set_pitch(SoundHandle handle, float pitch) {
    auto it = impl_->sounds.find(handle);
    if (it != impl_->sounds.end()) {
        ma_sound_set_pitch(it->second, pitch);
    }
}

void AudioEngine::set_position(SoundHandle handle, const glm::vec3& position) {
    auto it = impl_->sounds.find(handle);
    if (it != impl_->sounds.end()) {
        ma_sound_set_position(it->second, position.x, position.y, position.z);
    }
}

void AudioEngine::set_listener_position(const glm::vec3& position) {
    ma_engine_listener_set_position(&impl_->engine, 0, position.x, position.y, position.z);
}

void AudioEngine::set_listener_orientation(const glm::vec3& forward, const glm::vec3& up) {
    ma_engine_listener_set_direction(&impl_->engine, 0, forward.x, forward.y, forward.z);
    ma_engine_listener_set_world_up(&impl_->engine, 0, up.x, up.y, up.z);
}

void AudioEngine::set_master_volume(float volume) {
    ma_engine_set_volume(&impl_->engine, volume);
}

} // namespace miraeboy

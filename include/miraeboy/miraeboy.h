#pragma once

// Miraeboy Engine - Unified include header

#include "miraeboy/core/engine.h"
#include "miraeboy/core/log.h"
#include "miraeboy/renderer/renderer.h"
#include "miraeboy/renderer/texture.h"
#include "miraeboy/ecs/scene.h"
#include "miraeboy/ecs/components.h"
#include "miraeboy/physics/physics_world.h"
#include "miraeboy/audio/audio_engine.h"
#include "miraeboy/debug/debug_ui.h"
#include "miraeboy/utils/task_scheduler.h"
#include "miraeboy/utils/asset_loader.h"

#ifdef MIRAEBOY_SCRIPTING_ENABLED
#include "miraeboy/scripting/script_engine.h"
#endif

#define MIRAEBOY_VERSION_MAJOR 0
#define MIRAEBOY_VERSION_MINOR 1
#define MIRAEBOY_VERSION_PATCH 0

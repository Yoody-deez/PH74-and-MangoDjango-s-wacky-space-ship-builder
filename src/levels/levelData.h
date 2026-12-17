#pragma once

#include <vector>

#include "../core/vector3.h"
#include "../gameplay/platform.h"
#include "../gameplay/target.h"
#include "../gameplay/cannon.h"
#include "../gameplay/endPlatform.h"

struct LevelData {
    Vector3 spawnPosition;

    std::vector<Platform> platforms;
    std::vector<Target> targets;
    std::vector<Cannon> cannons;

    EndPlatform endPlatform;
};
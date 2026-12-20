#pragma once

#include "config-utils/shared/config-utils.hpp"
#include "UnityEngine/Vector3.hpp"

// Declare the mod config with the name Config, which determines the get() function name
// This would generate getConfig(), DECLARE_CONFIG(ModCfg) would generate getModCfg()
DECLARE_CONFIG(Config) {
    // Create a config value
    // Parameters: (C++ name, type, title, default value, optional description)
    CONFIG_VALUE(CameraPosition, UnityEngine::Vector3, "Camera Position", UnityEngine::Vector3(2.5f, 0.25f, 2.5f));

    // Like with custom types, you can also have regular C++ struct or class contents here
};
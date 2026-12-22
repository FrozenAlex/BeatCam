#pragma once
#include "HMUI/ViewController.hpp"

namespace UnityEngine {
class Camera;
}

void DidActivate(HMUI::ViewController* self, bool firstActivation, bool, bool);

namespace BeatCam::Settings {
void updateCameraPreview(UnityEngine::Camera* camera);
}

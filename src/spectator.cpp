#include "spectator.hpp"

#include "main.hpp"
#include "publisher.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>

#include "UnityEngine/Camera.hpp"
#include "UnityEngine/CameraClearFlags.hpp"
#include "UnityEngine/Color.hpp"
#include "UnityEngine/GameObject.hpp"
#include "UnityEngine/Material.hpp"
#include "UnityEngine/Object.hpp"
#include "UnityEngine/RenderSettings.hpp"
#include "UnityEngine/StereoTargetEyeMask.hpp"
#include "UnityEngine/Transform.hpp"
#include "UnityEngine/Vector3.hpp"

namespace BeatCam::Spectator {
namespace {
// The spectator survives scene loads; the headset camera may change between scenes.
UnityW<UnityEngine::GameObject> spectatorObject;
UnityW<UnityEngine::Camera> spectatorCamera;
UnityW<UnityEngine::Camera> trackedCamera;
Publisher publisher;
bool hadTracking = false;
bool poseLocked = false;
float forwardX = 0.0f;
float forwardZ = 1.0f;
std::chrono::steady_clock::time_point nextRegistrationAttempt{};
std::chrono::seconds registrationRetryDelay{5};
}

void update() {
    // Reacquire each frame so scene transitions cannot leave a stale camera reference.
    auto mainCamera = UnityEngine::Camera::get_main();
    if (!mainCamera) {
        if (hadTracking) {
            logger.info("Waiting for the main camera after a scene change");
            publisher.suspend(spectatorCamera ? spectatorCamera.ptr() : nullptr);
            hadTracking = false;
        }
        trackedCamera = nullptr;
        return;
    }
    if (!trackedCamera || trackedCamera.ptr() != mainCamera.ptr()) {
        if (hadTracking) publisher.suspend(spectatorCamera ? spectatorCamera.ptr() : nullptr);
        trackedCamera = mainCamera;
        hadTracking = true;
        logger.info("Following the current main camera");
        logger.info("Background diagnostics: main camera clear flags={}, scene skybox={}, main camera skybox={}",
                    static_cast<int>(mainCamera->get_clearFlags()),
                    static_cast<bool>(UnityEngine::RenderSettings::get_skybox()),
                    static_cast<bool>(mainCamera->get_skyboxMaterial()));
    }

    auto mainTransform = mainCamera->get_transform();
    if (!mainTransform) {
        publisher.suspend(spectatorCamera ? spectatorCamera.ptr() : nullptr);
        return;
    }

    if (!spectatorCamera) {
        publisher.stop(nullptr);
        if (spectatorObject) UnityEngine::Object::Destroy(spectatorObject.ptr());
        poseLocked = false;
        auto* object = UnityEngine::GameObject::New_ctor("BeatCam Spectator");
        UnityEngine::Object::DontDestroyOnLoad(object);
        auto* camera = object->AddComponent<UnityEngine::Camera*>();
        camera->set_enabled(false);
        camera->set_stereoTargetEye(UnityEngine::StereoTargetEyeMask::None);
        camera->set_clearFlags(mainCamera->get_clearFlags());
        camera->set_fieldOfView(70.0f);
        spectatorObject = object;
        spectatorCamera = camera;
        logger.info("Created spectator camera");
        nextRegistrationAttempt = {};
        registrationRetryDelay = std::chrono::seconds{5};
    }

    spectatorCamera->set_backgroundColor(mainCamera->get_backgroundColor());
    spectatorCamera->set_nearClipPlane(mainCamera->get_nearClipPlane());
    spectatorCamera->set_farClipPlane(mainCamera->get_farClipPlane());
    spectatorCamera->set_cullingMask(mainCamera->get_cullingMask());
    spectatorCamera->set_depthTextureMode(mainCamera->get_depthTextureMode());
    spectatorCamera->set_fieldOfView(mainCamera->get_fieldOfView());
    spectatorCamera->set_clearFlags(mainCamera->get_clearFlags());

    if (!poseLocked) {
        auto head = mainTransform->get_position();

        auto root = mainTransform->get_root();
        auto forward = root ? root->get_forward() : mainTransform->get_forward();
        float horizontalLength = std::sqrt(forward.x * forward.x + forward.z * forward.z);
        if (horizontalLength > 0.001f) {
            forwardX = forward.x / horizontalLength;
            forwardZ = forward.z / horizontalLength;
        }
        auto* transform = spectatorObject->get_transform().ptr();
        transform->set_position(UnityEngine::Vector3(head.x - 2.5f * forwardX, head.y + 0.25f, head.z - 2.5f * forwardZ));
        transform->LookAt(UnityEngine::Vector3(head.x + 3.0f * forwardX, head.y, head.z + 3.0f * forwardZ));
        poseLocked = true;
        logger.info("Locked spectator camera world pose");
    }

    auto now = std::chrono::steady_clock::now();
    if (!publisher.isRegistered() && now >= nextRegistrationAttempt) {
        if (publisher.start(spectatorCamera.ptr())) {
            registrationRetryDelay = std::chrono::seconds{5};
        } else {
            logger.warn("Publisher registration failed; retrying in {} seconds", registrationRetryDelay.count());
            nextRegistrationAttempt = now + registrationRetryDelay;
            if (registrationRetryDelay < std::chrono::seconds{60}) {
                registrationRetryDelay = std::min(registrationRetryDelay * 2, std::chrono::seconds{60});
            }
        }
    }
    publisher.update(spectatorCamera.ptr());
}

void destroy() {
    publisher.stop(spectatorCamera ? spectatorCamera.ptr() : nullptr);
    if (spectatorObject) UnityEngine::Object::Destroy(spectatorObject.ptr());
    spectatorObject = nullptr;
    spectatorCamera = nullptr;
    trackedCamera = nullptr;
    hadTracking = false;
    poseLocked = false;
    nextRegistrationAttempt = {};
    registrationRetryDelay = std::chrono::seconds{5};
}
}
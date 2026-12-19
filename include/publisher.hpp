#pragma once

#include <chrono>
#include <cstdint>

namespace UnityEngine {
class Camera;
class RenderTexture;
}

namespace BeatCam {

class Publisher {
public:
    bool start(UnityEngine::Camera* camera);
    void update(UnityEngine::Camera* camera);
    void suspend(UnityEngine::Camera* camera);
    void stop(UnityEngine::Camera* camera);
    bool isRegistered() const { return registered; }

private:
    using Register = bool (*)(int, int, int, int, const char*, const char*);
    using Unregister = void (*)(int);
    using IsCapturing = bool (*)(int);
    using SetTexture = void (*)(void*);
    using GetRenderEvent = void* (*)();

    bool initialize();
    bool ensureTextures(bool& recreated);
    UnityEngine::RenderTexture* texture(int index);

    void* library = nullptr;
    Register registerCamera = nullptr;
    Unregister unregisterCamera = nullptr;
    IsCapturing isCapturing = nullptr;
    SetTexture setTexture = nullptr;
    GetRenderEvent getRenderEvent = nullptr;
    uint32_t textures[2] = {};
    bool registered = false;
    bool capturing = false;
    bool pendingFrame = false;
    int frameIndex = 0;
    std::chrono::steady_clock::time_point lastRender{};
    std::chrono::steady_clock::time_point nextTextureRetry{};
};

} // namespace BeatCam
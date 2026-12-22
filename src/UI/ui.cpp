#include "ui.hpp"

#include "bsml/shared/BSML.hpp"
#include "bsml/shared/Helpers/getters.hpp"
#include "config.hpp"

#include <chrono>

#include "UnityEngine/Camera.hpp"
#include "UnityEngine/Experimental/Rendering/GraphicsFormat.hpp"
#include "UnityEngine/GameObject.hpp"
#include "UnityEngine/HideFlags.hpp"
#include "UnityEngine/Object.hpp"
#include "UnityEngine/RectTransform.hpp"
#include "UnityEngine/RenderTexture.hpp"
#include "UnityEngine/RenderTextureFormat.hpp"
#include "UnityEngine/UI/LayoutElement.hpp"
#include "UnityEngine/UI/RawImage.hpp"

namespace {
SafePtrUnity<HMUI::ViewController> settingsView;
SafePtrUnity<UnityEngine::UI::RawImage> previewImage;
std::array<SafePtrUnity<UnityEngine::RenderTexture>, 2> previewTextures;
std::size_t previewBuffer = 0;
std::chrono::steady_clock::time_point nextPreviewFrame{};

void hidePreview() {
    if (previewImage && previewImage->get_gameObject()->get_activeSelf()) {
        previewImage->get_gameObject()->SetActive(false);
        previewImage->set_texture(nullptr);
    }
    for (auto& texture : previewTextures) {
        if (texture) {
            texture->Release();
            UnityEngine::Object::Destroy(texture.ptr());
        }
        texture.clear();
    }
    nextPreviewFrame = {};
}
}

void BeatCam::Settings::updateCameraPreview(UnityEngine::Camera* camera) {
    if (!camera || !getConfig().ShowCameraPreview.GetValue() || !settingsView || !previewImage ||
        !settingsView->get_isActivated() || !settingsView->get_isInViewControllerHierarchy() ||
        !settingsView->get_gameObject()->get_activeInHierarchy()) {
        if (nextPreviewFrame != std::chrono::steady_clock::time_point{}) hidePreview();
        return;
    }

    const auto now = std::chrono::steady_clock::now();
    if (now < nextPreviewFrame) return;
    nextPreviewFrame = now + std::chrono::milliseconds{50};

    // Render into the buffer the UI is not displaying.
    auto& texture = previewTextures[previewBuffer];
    if (!texture) {
        auto* created = UnityEngine::RenderTexture::New_ctor(640, 360, 0, UnityEngine::RenderTextureFormat::ARGB32);
        if (!created) return;
        created->set_hideFlags(UnityEngine::HideFlags::DontUnloadUnusedAsset);
        created->set_depthStencilFormat(UnityEngine::Experimental::Rendering::GraphicsFormat::D24_UNorm_S8_UInt);
        texture = created;
    }
    if (!texture->IsCreated() && !texture->Create()) {
        nextPreviewFrame = now + std::chrono::seconds{1};
        return;
    }

    auto previousTarget = camera->get_targetTexture();
    camera->set_targetTexture(texture.ptr());
    camera->Render();
    camera->set_targetTexture(previousTarget ? previousTarget.ptr() : nullptr);

    previewImage->set_texture(texture.ptr());
    auto imageObject = previewImage->get_gameObject();
    if (!imageObject->get_activeSelf()) imageObject->SetActive(true);
    previewBuffer = 1 - previewBuffer;
}

// addedToHierarchy and screenSystemEnabling are generally not needed
void DidActivate(HMUI::ViewController* self, bool firstActivation, bool, bool) {
    if (!firstActivation)
        return;

    auto container = BSML::Lite::CreateScrollableSettingsContainer(self);

    hidePreview();
    settingsView = self;
    AddConfigValueToggle(container, getConfig().ShowCameraPreview);
    auto* imageObject = UnityEngine::GameObject::New_ctor("BeatCam Camera Preview");
    imageObject->SetActive(false);
    auto* image = imageObject->AddComponent<UnityEngine::UI::RawImage*>();
    image->set_material(BSML::Helpers::GetUINoGlowMat());
    image->set_raycastTarget(false);
    auto rect = image->get_rectTransform();
    rect->SetParent(container->get_transform().ptr(), false);
    rect->set_sizeDelta({48.0f, 27.0f});
    auto* layout = imageObject->AddComponent<UnityEngine::UI::LayoutElement*>();
    layout->set_preferredWidth(48.0f);
    layout->set_preferredHeight(27.0f);
    previewImage = image;

    AddConfigValueIncrementVector3(container, getConfig().CameraPosition, 2, 0.05f);
    AddConfigValueIncrementFloat(container, getConfig().CameraFOV, 1, 1.0f, 1.0f, 179.0f);

    auto& fps = getConfig().CameraFPS;
    fps.SetValue(BeatCam::configuredCaptureFps(), false);
    AddConfigValueIncrementInt(container, fps, 1, BeatCam::minCaptureFps, BeatCam::maxCaptureFps);

    std::array<std::string_view, BeatCam::captureResolutions.size()> resolutionLabels{};
    for (std::size_t i = 0; i < resolutionLabels.size(); ++i) {
        resolutionLabels[i] = BeatCam::captureResolutions[i].label;
    }
    auto& resolution = getConfig().CameraResolution;
    resolution.SetValue(BeatCam::configuredCaptureResolution(), false);
    AddConfigValueDropdownEnum(container, resolution, resolutionLabels);
}

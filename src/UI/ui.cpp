#include "bsml/shared/BSML.hpp"
#include "config.hpp"

// addedToHierarchy and screenSystemEnabling are generally not needed
void DidActivate(HMUI::ViewController* self, bool firstActivation, bool, bool) {
    if (!firstActivation)
        return;

    auto container = BSML::Lite::CreateScrollableSettingsContainer(self);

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

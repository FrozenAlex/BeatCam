#include "bsml/shared/BSML.hpp"
#include "config.hpp"

// addedToHierarchy and screenSystemEnabling are generally not needed
void DidActivate(HMUI::ViewController* self, bool firstActivation, bool, bool) {
    if (!firstActivation)
        return;

    auto container = BSML::Lite::CreateScrollableSettingsContainer(self);

    AddConfigValueIncrementVector3(container, getConfig().CameraPosition, 2, 0.05f);
}
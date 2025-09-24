#include <XRInput.hpp>

bool XRInput::GetBoolFeature(BoolFeature feature, Controller con) {
    (void)feature;
    (void)con;
    return false;
}

float XRInput::GetFloatFeature(FloatFeature feature, Controller con) {
    (void)feature;
    (void)con;
    return 0.0f;
}

Vector2 XRInput::GetVector2Feature(Vector2Feature feature, Controller con) {
    (void)feature;
    (void)con;
    return {};
}

void XRInput::SendHapticImpulse(Controller con, float amp, float dur) {
    (void)con;
    (void)amp;
    (void)dur;
}


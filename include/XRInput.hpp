#pragma once

#include <string>

struct Vector2 {
    float x = 0.0f;
    float y = 0.0f;
};

enum class Controller {
    Left,
    Right
};

enum class BoolFeature {
    PrimaryButton,
    PrimaryTouch,
    SecondaryButton,
    SecondaryTouch,
    GripButton,
    TriggerButton,
    MenuButton,
    Primary2DAxisClick,
    Primary2DAxisTouch,
    Secondary2DAxisClick,
    Secondary2DAxisTouch
};

enum class FloatFeature {
    Trigger,
    Grip
};

enum class Vector2Feature {
    Primary2DAxis,
    Secondary2DAxis
};

class XRInput {
public:
    static bool GetBoolFeature(BoolFeature feature, Controller con);
    static float GetFloatFeature(FloatFeature feature, Controller con);
    static Vector2 GetVector2Feature(Vector2Feature feature, Controller con);
    static void SendHapticImpulse(Controller con, float amp, float dur);
};


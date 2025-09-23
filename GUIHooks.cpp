#include "GUIInclude.hpp"
#include "BNMIncludes.hpp"  // make sure this includes BNMResolve or Unity headers

GUIManager* inst;
void (*Awake)(void*);
void new_Awake(void* instance) {
    Awake(instance);
    inst = new GUIManager();
    inst->Init(GameObject::Find("Main Camera")->GetTransform(), TextAnchor::UpperRight, nullptr);
    inst->SetText("https://discord.gg/wWpBfEqAMs");
}
__attribute__((constructor))
void lib_main() {
    LOGI("🌌 777 GUI LOADING");
    // Change "MainMenuController" to something real from your game
    BNM::Hook("Assembly-CSharp", "MainMenuController", "Awake", &new_Awake, &Awake);
}

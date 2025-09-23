#pragma once
#include <jni.h>
#include "BNMIncludes.hpp"
#include "../../../../../../../BNM-UnityXRGUITemplate-main/BNM-UnityXRGUITemplate-main/BNMResolve.hpp"
#include "SDK/AnimalCompany.hpp"

#include "XRInput.hpp"

using namespace BNM;
using namespace BNM::UnityEngine;
using namespace BNM::IL2CPP;
using namespace BNM::Structures::Unity;
using namespace std;
using namespace BNM::Structures;
using namespace BNM::UnityEngine;
using namespace BNM::IL2CPP;

class GunUtility {
private:

    GameObject* pointer = nullptr;
    Class Physics;
    Method<bool> Raycast;
    int layerMask;

    Class Shader;
    Method<Il2CppObject*> FindShader;

    Material* standardMat;

    function<void(RaycastHit hit)> call;

    void ChangeColor(GameObject* obj, Color col) {
        Renderer* mr = (Renderer*)obj->GetComponent(Renderer::GetType());
        Material* mat = mr->GetMaterial();
        mat->SetColor(col);
    }

public:
    GunUtility(function<void(RaycastHit hit)> gunCallMethod) : call(gunCallMethod) {
        Physics = Class("UnityEngine", "Physics");
        std::vector<Method<bool>> methods {};
        for (auto m : Physics.GetMethods(false)) {
            if (std::string(m._data->name) == "Raycast") {
                methods.emplace_back(m);
            }
        }
        Raycast = methods[5];
        layerMask = ~(1 << 15);

        Shader = Class("UnityEngine", "Shader");
        FindShader = Shader.GetMethod("Find", 1);

        standardMat = (Material*)Material::GetClass().CreateNewObjectParameters(FindShader(CreateMonoString("Universal Render Pipeline/Lit")));
    };

    void DoGun() {
        if (XRInput::GetFloatFeature(FloatFeature::Grip, Controller::CRight) > .5f) {
            RaycastHit hit;
            AnimalCompany::GorillaLocomotion* playerInstance = AnimalCompany::GorillaLocomotion::get_Instance<AnimalCompany::GorillaLocomotion*>();
            Transform* hand = playerInstance->rightHandTransform<Transform*>();
            Vector3 handPos = hand->GetPosition();
            Vector3 handUp = hand->GetUp();

            if (Raycast(handPos, -handUp, &hit, std::numeric_limits<float>::infinity(), layerMask)) {
                if (pointer == nullptr) {
                    pointer = GameObject::CreatePrimitive(PrimitiveType::Sphere);
                    Object* coll = pointer->GetComponent(Collider::GetType());
                    GameObject::Destroy(coll);
                    pointer->GetTransform()->SetLocalScale(Vector3::one / 10.0f);

                    LineRenderer* lineRenderer = (LineRenderer*)pointer->AddComponent(LineRenderer::GetClass().GetMonoType());
                    lineRenderer->SetUseWorldScape(true);;
                    lineRenderer->SetStartWidth(.025f);;
                    lineRenderer->SetEndWidth(.025f);
                    lineRenderer->SetStartColor(Color::white);
                    lineRenderer->SetEndColor(Color::white);
                }
                Transform* gunTran = pointer->GetTransform();
                LineRenderer* lr = (LineRenderer*)pointer->GetComponent(LineRenderer::GetType());
                Renderer* pr = (Renderer*)pointer->GetComponent(Renderer::GetType());

                lr->SetMaterial(standardMat);
                pr->SetMaterial(standardMat);

                vector<Vector3> possss = {
                        hit.point,
                        handPos
                };
                for (int i = 0; i < possss.size(); ++i) {
                    lr->SetPosition(i, possss[i]);
                }
                gunTran->SetPosition(hit.point);;

                if (XRInput::GetFloatFeature(FloatFeature::Trigger, Controller::CRight) > 0.5f) {
                    call(hit);
                    ChangeColor(pointer, Color::red);
                } else {
                    ChangeColor(pointer, Color::white);
                }
            }
        } else {
            if (pointer != nullptr) {
                GameObject::Destroy(pointer);
                pointer = nullptr;
            }
        }
    }

};
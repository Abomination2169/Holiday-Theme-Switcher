#include "beatsaber-hook/shared/safeptr.hpp"
#include "NewYears/newYears.hpp"
#include "logging.hpp"
#include "assets.hpp"
#include "bsml/shared/Helpers/utilities.hpp"
#include "UnityEngine/GameObject.hpp"
#include "UnityEngine/Transform.hpp"
#include "UnityEngine/PrimitiveType.hpp"
#include "UnityEngine/MeshRenderer.hpp"
#include "UnityEngine/Material.hpp"
#include "UnityEngine/Shader.hpp"
#include "UnityEngine/Texture2D.hpp"
#include "UnityEngine/Color.hpp"
#include "UnityEngine/Vector3.hpp"
#include "UnityEngine/Quaternion.hpp"
#include "UnityEngine/Time.hpp"
#include "UnityEngine/MonoBehaviour.hpp"
#include "custom-types/shared/macros.hpp"
#include <cmath>
#include <algorithm>

using namespace UnityEngine;

DECLARE_CLASS_CODEGEN(NewYears, BallGlitterDriver, UnityEngine::MonoBehaviour) {
    DECLARE_INSTANCE_METHOD(void, Update);
};
DEFINE_TYPE(NewYears, BallGlitterDriver);

namespace NewYears::ball {
    static safe_ptr<GameObject*, true> root;
    void StartGlitter();

    void Create() {
        if (root) return;
        auto logo = GameObject::Find("SaberLogo");
        if (!logo) {
            WARNING("New Year's: SaberLogo anchor not found");
            return;
        }

        // Increase billboard dimensions by 33% over the original 4.3 units while retaining the top-edge alignment with SABER.
        // One transparent, textured quad replaces the 100+ primitive spheres.
        auto quad = GameObject::CreatePrimitive(PrimitiveType::Quad);
        if (!quad) return;
        quad->name = "NewYearsMidnightBall";
        const Vector3 p = logo->transform->position;
        quad->transform->position = Vector3(p.x - 0.30f, p.y - 4.3595f, p.z + 0.15f);
        quad->transform->rotation = Quaternion::get_identity();
        quad->transform->localScale = Vector3(5.719f, 5.719f, 1.0f);

        auto renderer = quad->GetComponent<MeshRenderer*>();
        auto shader = Shader::Find("Sprites/Default");
        if (!renderer || !shader) {
            WARNING("New Year's: PNG billboard renderer/shader unavailable");
            GameObject::Destroy(quad);
            return;
        }
        auto material = renderer->get_material();
        if (!material) {
            GameObject::Destroy(quad);
            return;
        }
        auto texture = BSML::Utilities::LoadTextureRaw(
            static_cast<ArrayW<uint8_t>>(IncludedAssets::new_year_crystal_ball_png));
        if (!texture) {
            WARNING("New Year's: PNG billboard texture unavailable");
            GameObject::Destroy(quad);
            return;
        }
        material->set_shader(shader);
        material->SetTexture(StringW("_MainTex"), texture);
        material->SetColor(StringW("_Color"), Color(1, 1, 1, 1));
        root = quad;
        INFO("New Year's: transparent PNG ball billboard created");
    }

    // Keep the original billboard independent of experimental lighting.
    static safe_ptr<GameObject*, true> overlay;
    static safe_ptr<Texture2D*, true> mask;
    static ArrayW<Color> source;
    static ArrayW<Color> frame;
    static int width = 0, height = 0;
    static float nextFrame = 0;
    void StopGlitter() {
        if (overlay) GameObject::Destroy(overlay.ptr());
        overlay = nullptr;
        if (mask) GameObject::Destroy(mask.ptr());
        mask = nullptr;
        source = nullptr;
        frame = nullptr;
    }
    void StartGlitter() {
        if (!root) Create();
        if (overlay || !root) return;
        // Decode a separate copy; never write to the original billboard.
        auto copy = BSML::Utilities::LoadTextureRaw(
            static_cast<ArrayW<uint8_t>>(IncludedAssets::new_year_crystal_ball_png));
        if (!copy || !copy->get_isReadable()) {
            WARNING("New Years: independent bulb mask unavailable");
            return;
        }
        width = copy->get_width();
        height = copy->get_height();
        source = copy->GetPixels(0);
        if (!source || width <= 0 || height <= 0) return;
        frame = copy->GetPixels(0);
        mask = copy;
        for (int i=0;i<frame.size();++i) {
            auto c = source[i];
            float lo = std::min(c.r,std::min(c.g,c.b));
            float hi = std::max(c.r,std::max(c.g,c.b));
            frame[i] = Color(1,1,1,(lo > 0.48f && hi-lo < 0.24f) ? c.a : 0);
        }
        mask->SetPixels(frame,0);
        mask->Apply(false,false);
        auto shader = Shader::Find("Sprites/Default");
        if (!shader) { StopGlitter(); return; }
        auto q = GameObject::CreatePrimitive(PrimitiveType::Quad);
        if (!q) { StopGlitter(); return; }
        overlay = q;
        q->name = "NewYearsIndependentBulbMask";
        q->transform->SetParent(root->transform,false);
        q->transform->localPosition = Vector3(0,0,-0.12f);
        q->transform->localScale = Vector3(1,1,1);
        auto renderer = q->GetComponent<MeshRenderer*>();
        if (!renderer) { StopGlitter(); return; }
        auto mat = renderer->get_material();
        if (!mat) { StopGlitter(); return; }
        mat->set_shader(shader);
        mat->set_renderQueue(3100);
        mat->SetTexture(StringW("_MainTex"),mask.ptr());
        mat->SetColor(StringW("_Color"),Color(1,1,1,1));
        nextFrame = 0;
        q->AddComponent<NewYears::BallGlitterDriver*>();
    }
    void TickGlitter() {
        if (!overlay || !mask || !frame || !source) return;
        float t = Time::get_realtimeSinceStartup();
        if (t < nextFrame) return;
        nextFrame = t + 0.2f;
        const Color palette[6] = {Color(1,.25f,.35f,1),Color(.25f,.7f,1,1),Color(.8f,.3f,1,1),Color(.25f,1,.5f,1),Color(1,.8f,.25f,1),Color(1,1,1,1)};
        for (int i=0;i<frame.size();++i) {
            if (frame[i].a <= 0) continue;
            float stripe = (float(i/width)/height + .35f*float(i%width)/width)*10 - t*1.2f;
            int band = int(std::floor(stripe));
            float f = stripe - std::floor(stripe);
            float pulse = .65f + .35f*(.5f-.5f*std::cos(f*6.283185f));
            auto c = palette[(band%6+6)%6];
            frame[i] = Color(c.r*pulse,c.g*pulse,c.b*pulse,source[i].a);
        }
        mask->SetPixels(frame,0);
        mask->Apply(false,false);
    }

    void Destroy() {
        StopGlitter();
        if (root) {
            GameObject::Destroy(root.ptr());
            root = nullptr;
        }
    }
}

void NewYears::BallGlitterDriver::Update() { NewYears::ball::TickGlitter(); }

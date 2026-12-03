#include "beatsaber-hook/shared/safeptr.hpp"
#include "NewYears/newYears.hpp"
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
#include "UnityEngine/Camera.hpp"
#include "UnityEngine/Collider.hpp"
#include "UnityEngine/MonoBehaviour.hpp"
#include "UnityEngine/Time.hpp"
#include "custom-types/shared/macros.hpp"
#include <algorithm>
#include <array>

using namespace UnityEngine;

DECLARE_CLASS_CODEGEN(NewYears, ResultsBallPulse, UnityEngine::MonoBehaviour) {
    DECLARE_INSTANCE_METHOD(void, Update);
};
DEFINE_TYPE(NewYears, ResultsBallPulse);

namespace NewYears::ball {
static safe_ptr<GameObject*, true> root;
static safe_ptr<GameObject*, true> resultsBall;
static safe_ptr<Material*, true> resultsMaterial;
static float resultsStartedAt;
static safe_ptr<Texture2D*, true> ballTexture;

static bool SetUpBall(GameObject* quad) {
    auto renderer = quad->GetComponent<MeshRenderer*>();
    auto shader = Shader::Find("Sprites/Default");
    if (!renderer || !shader) return false;
    auto material = renderer->get_material();
    if (!material) return false;
    if (!ballTexture) {
        ballTexture = BSML::Utilities::LoadTextureRaw(
            static_cast<ArrayW<uint8_t>>(IncludedAssets::new_year_crystal_ball_png));
    }
    if (!ballTexture) return false;
    material->set_shader(shader);
    material->SetTexture(StringW("_MainTex"), ballTexture.ptr());
    material->SetColor(StringW("_Color"), Color(1, 1, 1, 1));
    return true;
}

void Create() {
    if (root) return;
    auto logo = GameObject::Find("SaberLogo");
    if (!logo) return;
    GameObject* quad = GameObject::CreatePrimitive(PrimitiveType::Quad);
    if (!quad) return;
    quad->name = "NewYearsMidnightBall";
    const Vector3 p = logo->transform->position;
    quad->transform->position = Vector3(p.x - 0.30f, p.y - 4.3595f, p.z + 0.15f);
    quad->transform->rotation = Quaternion::get_identity();
    quad->transform->localScale = Vector3(5.719f, 5.719f, 1.0f);
    if (!SetUpBall(quad)) { GameObject::Destroy(quad); return; }
    root = quad;
}

void EndResultsPulse() {
    if (resultsBall) {
        resultsBall->SetActive(false);
        GameObject::Destroy(resultsBall.ptr());
    }
    if (resultsMaterial) GameObject::Destroy(resultsMaterial.ptr());
    resultsBall = nullptr;
    resultsMaterial = nullptr;
}

void BeginResultsPulse() {
    if (resultsBall) return;
    auto camera = Camera::get_main();
    if (!camera) return;
    GameObject* quad = GameObject::CreatePrimitive(PrimitiveType::Quad);
    if (!quad) return;
    quad->name = "NewYearsResultsBall";
    auto view = camera->get_transform();
    auto position = view->get_position();
    auto forward = view->get_forward();
    auto up = view->get_up();
    quad->transform->position = Vector3(
        position.x + 5.3f * forward.x + 1.5f * up.x,
        position.y + 5.3f * forward.y + 1.5f * up.y,
        position.z + 5.3f * forward.z + 1.5f * up.z);
    quad->transform->rotation = view->get_rotation();
    quad->transform->localScale = Vector3(0.9f, 0.9f, 1.0f);
    if (auto* collider = quad->GetComponent<Collider*>()) collider->set_enabled(false);
    if (!SetUpBall(quad)) { GameObject::Destroy(quad); return; }
    resultsBall = quad;
    resultsMaterial = quad->GetComponent<MeshRenderer*>()->get_material();
    resultsStartedAt = Time::get_unscaledTime();
    if (!quad->AddComponent<NewYears::ResultsBallPulse*>()) EndResultsPulse();
}

void UpdateResultsPulse() {
    if (!resultsBall || !resultsMaterial) return;
    constexpr float duration = 3.0f;
    constexpr float secondsPerColor = 0.6f;
    const std::array<Color, 6> colors{
        Color(1.0f, 0.35f, 0.50f, 1.0f), Color(1.0f, 0.82f, 0.25f, 1.0f),
        Color(0.40f, 1.0f, 0.68f, 1.0f), Color(0.30f, 0.85f, 1.0f, 1.0f),
        Color(0.78f, 0.42f, 1.0f, 1.0f), Color(1.0f, 1.0f, 1.0f, 1.0f)
    };
    const float elapsed = Time::get_unscaledTime() - resultsStartedAt;
    if (elapsed >= duration) { EndResultsPulse(); return; }
    const float progress = elapsed / secondsPerColor;
    const auto segment = std::min(static_cast<std::size_t>(progress), colors.size() - 2);
    const float fraction = progress - static_cast<float>(segment);
    const float blend = fraction * fraction * (3.0f - 2.0f * fraction);
    auto color = Color::Lerp(colors[segment], colors[segment + 1], blend);
    color.a = elapsed > 2.55f ? (duration - elapsed) / 0.45f : 1.0f;
    resultsMaterial->SetColor(StringW("_Color"), color);
}

void Destroy() {
    if (root) {
        GameObject::Destroy(root.ptr());
        root = nullptr;
    }
}
}

void NewYears::ResultsBallPulse::Update() {
    NewYears::ball::UpdateResultsPulse();
}

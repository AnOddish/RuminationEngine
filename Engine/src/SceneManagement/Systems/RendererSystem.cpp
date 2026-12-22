#include "SceneManagement/Systems/RendererSystem.h"

#include "Core/ServiceLocator.h"
#include "Core/Renderer.h"

#include "SceneManagement/ECS/Entity.h"

#include <algorithm>

using namespace RUM;

void RendererSystem::Render(Registry& registry) {
	auto& renderer = ServiceLocator::Get<Renderer>();

	bool cameraFound = false;
	glm::vec2 cameraPos {0.f, 0.f};
	float cameraZoom = 1.f;
	auto cameraView = registry.GetView<TransformComponent, CameraComponent>();
	for (auto entity : cameraView) {
		auto& transform = registry.Get<TransformComponent>(entity);
		auto& cam = registry.Get<CameraComponent>(entity);
		if (cam.mainCamera) {
			cameraZoom = cam.zoom;
			cameraPos = transform.position;
			cameraFound = true;
			break;
		}
	}

	if (cameraFound) {
		renderer.SetCameraData(cameraPos, cameraZoom);
	}

	std::vector<entt::entity> entitiesRenderOrder;
	auto view = registry.GetView<TransformComponent, TextureComponent>();

	for (auto& entity : view) {
		entitiesRenderOrder.push_back(entity);
	}

	std::sort(entitiesRenderOrder.begin(), entitiesRenderOrder.end(), [&](entt::entity& a, entt::entity& b) {
		auto& textureA = view.get<TextureComponent>(a);
		auto& textureB = view.get<TextureComponent>(b);
		return textureA.layer < textureB.layer;
	});

	for (auto& entity : entitiesRenderOrder) {
		auto& texture = view.get<TextureComponent>(entity);
		auto& transform = view.get<TransformComponent>(entity);

		renderer.DrawTexture(texture.texture, transform);
	}
}
#include "SceneManagement/Systems/RendererSystem.h"

#include "Core/ServiceLocator.h"
#include "Core/Renderer.h"

#include "SceneManagement/ECS/Entity.h"

#include <algorithm>

using namespace RUM;

void RendererSystem::Render(Registry& registry) {
	auto& renderer = ServiceLocator::Get<Renderer>();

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

		ServiceLocator::Get<Renderer>().DrawTexture(texture.texture, transform);
	}
}
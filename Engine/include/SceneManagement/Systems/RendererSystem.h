#pragma once

#include "SceneManagement/ECS/Registry.h"

namespace RUM {
	class RendererSystem {
	public:
		void Render(Registry& registry);
	};
}
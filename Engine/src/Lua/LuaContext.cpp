#include "Lua/LuaContext.h"

#include "Core/Logger.h"
#include "SceneManagement/ECS/Components.h"

#include <glm/glm.hpp>

using namespace RUM;

LuaContext::LuaContext() {
	state.open_libraries(sol::lib::base);

	InitCore();
	InitMaths();
	InitECS();
	state.script("transform = TransformComponent.new()\ntransform.Rotation = 10\n print(transform.Rotation)");
}

void LuaContext::InitCore() {
	sol::table core = state.create_named_table("core");

	core.set_function("Log", [](std::string message) {
		Logger::Log(Logger::LUA, message);
	});
}

void LuaContext::InitMaths() {
	state.new_usertype<glm::vec2>("Vec2",
		"x", &glm::vec2::x,
		"y", &glm::vec2::y
	);
}

void LuaContext::InitECS() {
	state.new_usertype<TransformComponent>(
		"TransformComponent",
		"Position", &TransformComponent::position,
		"Scale", &TransformComponent::scale,
		"Rotation", &TransformComponent::rotation
	);
}
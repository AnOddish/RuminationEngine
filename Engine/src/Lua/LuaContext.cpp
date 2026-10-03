#include "Lua/LuaContext.h"

#include "Core/Logger.h"
#include "SceneManagement/ECS/Components.h"
#include "SceneManagement/ECS/Entity.h"

#include <glm/glm.hpp>

using namespace RUM;

LuaContext::LuaContext() {
	state.open_libraries(sol::lib::base);

	InitCore();
	InitMaths();
	InitECS();
}

LuaLoadResult LuaContext::LoadLuaSystem(std::filesystem::path path) {
	sol::load_result loaded = state.load_file(path.string());
	if (!loaded.valid()) {
		sol::error error = loaded;
		Logger::Log(Logger::ERROR, "Failed to load {}: {}", path.string(), error.what());
		return {nullptr, error.what()};
	}

	sol::protected_function_result result = loaded();

	if (!result.valid()) {
		sol::error error = result;
		Logger::Log(Logger::ERROR, "Failed to run {}: {}", path.string(), error.what());
		return {nullptr, error.what()};
	}

	sol::table definition = result.get<sol::table>();

	sol::object requiresObject = definition.get<sol::object>("requires");
	if (!requiresObject.is<sol::table>()) {
		Logger::Log(Logger::ERROR, "Lua system 'requires' must be a list");
		return {nullptr, "Theres no requires tabled"};
	}
	std::vector<std::string> requiredComponents;
	sol::table requirements = requiresObject.as<sol::table>();

	for (int i = 1; ; i++) {
		sol::object item = requirements.get<sol::object>(i);

		if (item.get_type() == sol::type::lua_nil) {
			break;
		}

		if (!item.is<std::string>()) {
			Logger::Log(Logger::ERROR, "Lua system requirements must be component names");
			return  {nullptr, "Lua components must be valid names"};
		}

		requiredComponents.push_back(item.as<std::string>());
	}
	
	sol::object updateObject = definition.get<sol::object>("update");
	if (updateObject.get_type() != sol::type::function) {
		Logger::Log(Logger::ERROR, "Lua system must provide an 'update' function");
		return {nullptr, "Lua system must provide an update function"};
	}

	sol::protected_function update = updateObject.as<sol::protected_function>();

	std::string name = {path.filename().generic_string()};
	return {std::make_unique<LuaSystem>(name, std::move(update), std::move(requiredComponents)), ""};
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

	state.new_usertype<Entity>(
		"Entity",
		sol::no_constructor,
		"add_component", [](Entity& entity, std::string name) {
			entity.AddComponent(name);
		},
		"get_transform", [](Entity& entity) -> TransformComponent& {
			return entity.Get<TransformComponent>();
		}
	);
}
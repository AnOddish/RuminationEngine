#include "Lua/LuaContext.h"

#include "Lua/LuaComponentRef.h"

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
	state.new_usertype<LuaComponentRef>(
		"ComponentRef",
		sol::no_constructor,
		"get", [](LuaComponentRef& ref, sol::this_state luaState, std::string field) {
			auto result = ref.Get(luaState, std::move(field));
			sol::state_view lua(luaState);

			sol::object value = sol::make_object(lua, sol::nil);
			sol::object error = sol::make_object(lua, sol::nil);

			if (result.data) {
				value = std::visit(
					[&](const auto& item) { return sol::make_object(lua, item); },
					*result.data
				);
			} else {
				error = sol::make_object(lua, result.error);
			}

			return std::make_tuple(value, error);
		},
		"set", [](LuaComponentRef& ref, sol::this_state luaState, std::string field, FieldType value) {
			std::string message;
			bool ok = ref.Set(std::move(field), value, message);

			sol::state_view lua(luaState);
			sol::object error = sol::make_object(lua, sol::nil);
			if (!ok) {
				error = sol::make_object(lua, message);
			}

			return std::make_tuple(ok, error);
		}
	);

	state.new_usertype<Entity>(
		"Entity",
		sol::no_constructor,
		"add_component", [](Entity& entity, std::string name) {
			entity.AddComponent(name);
		},
		"get_component", [](Entity& entity, std::string name){
			return  LuaComponentRef{entity, std::move(name)};
		}
	);
}
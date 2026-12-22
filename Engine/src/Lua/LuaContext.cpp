#include "Lua/LuaContext.h"

#include "Lua/LuaComponentRef.h"

#include "Core/Logger.h"
#include "SceneManagement/ECS/Components.h"
#include "SceneManagement/ECS/Entity.h"
#include "SceneManagement/SceneManager.h"

#include "Core/InputManager.h"
#include "Core/ServiceLocator.h"

#include <glm/glm.hpp>

using namespace RUM;

LuaContext::LuaContext() {
	state.open_libraries(sol::lib::base);

	InitCore();
	InitInput();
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
	
	std::optional<sol::protected_function> update;
	sol::object updateObject = definition.get<sol::object>("update");
	if (updateObject.get_type() == sol::type::function) {
		update = updateObject.as<sol::protected_function>();
	} else if (updateObject.get_type() != sol::type::lua_nil) {
		Logger::Log(Logger::ERROR, "Lua system 'update' must be a function when provided");
		return {nullptr, "Lua system 'update' must be a function when provided"};
	}

	std::optional<sol::protected_function> fixedUpdate;
	sol::object fixedUpdateObject = definition.get<sol::object>("fixed_update");
	if (fixedUpdateObject.get_type() == sol::type::function) {
		fixedUpdate = fixedUpdateObject.as<sol::protected_function>();
	} else if (fixedUpdateObject.get_type() != sol::type::lua_nil) {
		Logger::Log(Logger::ERROR, "Lua system 'fixed_update' must be a function when provided");
		return {nullptr, "Lua system 'fixed_update' must be a function when provided"};
	}

	if (!update && !fixedUpdate) {
		Logger::Log(Logger::ERROR, "Lua system must provide 'update' or 'fixed_update'");
		return {nullptr, "Lua system must provide 'update' or 'fixed_update'"};
	}

	std::string name = {path.filename().generic_string()};
	return {std::make_unique<LuaSystem>(name, std::move(update), std::move(fixedUpdate), std::move(requiredComponents)), ""};
}

LuaSchemaLoadResult LuaContext::LoadLuaComponent(std::filesystem::path path) {
	auto loaded = state.load_file(path.string());
    if (!loaded.valid()) {
        sol::error error = loaded;
        return {std::nullopt, error.what()};
    }

    auto executed = loaded();
    if (!executed.valid()) {
        sol::error error = executed;
        return {std::nullopt, error.what()};
    }

    sol::object result = executed.get<sol::object>();
    if (!result.is<sol::table>()) {
        return {std::nullopt, "Schema file must return a table"};
    }

    sol::table definition = result.as<sol::table>();

    sol::object nameObject = definition.get<sol::object>("name");
    if (!nameObject.is<std::string>()) {
        return {std::nullopt, "Schema must have a string 'name'"};
    }

    sol::object fieldsObject = definition.get<sol::object>("fields");
    if (!fieldsObject.is<sol::table>()) {
        return {std::nullopt, "Schema must have a 'fields' list"};
    }

    LuaComponentSchema schema;
    schema.name = nameObject.as<std::string>();
    sol::table fields = fieldsObject.as<sol::table>();
    std::unordered_set<std::string> fieldNames;

    for (int i = 1; ; ++i) {
        sol::object fieldObject = fields.get<sol::object>(i);
        if (fieldObject.get_type() == sol::type::lua_nil) {
            break;
        }
        if (!fieldObject.is<sol::table>()) {
            return {std::nullopt, "Each field definition must be a table"};
        }

        sol::table fieldTable = fieldObject.as<sol::table>();
        sol::object fieldNameObject = fieldTable.get<sol::object>("name");
        sol::object typeObject = fieldTable.get<sol::object>("type");
        sol::object defaultObject = fieldTable.get<sol::object>("default");

        if (!fieldNameObject.is<std::string>() ||
            !typeObject.is<std::string>() ||
            defaultObject.get_type() == sol::type::lua_nil) {
            return {std::nullopt, "Each field needs a name, type, and default"};
        }

        std::string fieldName = fieldNameObject.as<std::string>();
        std::string typeName = typeObject.as<std::string>();

        if (!fieldNames.insert(fieldName).second) {
            return {std::nullopt, "Duplicate field name: " + fieldName};
        }

        LuaFieldDefinition field;
        field.name = fieldName;

        if (typeName == "number" && defaultObject.is<double>()) {
            field.type = LuaFieldType::Number;
            field.defaultValue = static_cast<float>(defaultObject.as<double>());
        } else if (typeName == "boolean" && defaultObject.is<bool>()) {
            field.type = LuaFieldType::Boolean;
            field.defaultValue = defaultObject.as<bool>();
        } else if (typeName == "string" && defaultObject.is<std::string>()) {
            field.type = LuaFieldType::String;
            field.defaultValue = defaultObject.as<std::string>();
        } else {
            return {std::nullopt,
                "Default value doesn't match supported type for field: " + fieldName};
        }

        schema.fields.push_back(std::move(field));
    }

	schema.path = path;

    return {std::move(schema), {}};
}

void LuaContext::InitCore() {
	sol::table core = state.create_named_table("core");

	core.set_function("Log", [&](sol::this_state luaState, sol::object value) {
		sol::state_view currState = {luaState};
		sol::protected_function toString = currState["tostring"];
		sol::protected_function_result result = toString(value);

		if (!result.valid()) {
			sol::error error = result;
			Logger::Log(Logger::ERROR, "Lua tostring failed: {}", error.what());
			return;
		}

		Logger::Log(Logger::LUA, "{}", result.get<std::string>());
	});

	core.set_function("LoadScene", [&](sol::this_state luaState, sol::object value) {
		sol::state_view currState = {luaState};
		sol::protected_function toString = currState["tostring"];
		sol::protected_function_result result = toString(value);

		if (!result.valid()){
			sol::error error = result;
			Logger::Log(Logger::ERROR, "Lua tostring failed: {}", error.what());
		}

		ServiceLocator::Get<SceneManager>().SetActiveScene(result.get<std::string>());
	});
}

void LuaContext::InitInput(){
	sol::table input = state.create_named_table("Input");
	input.set_function("IsActionPressed", [&](sol::this_state luaState, sol::object value) -> bool{
		sol::state_view currState = {luaState};
		sol::protected_function toString = currState["tostring"];
		sol::protected_function_result result = toString(value);
		
		if (!result.valid()) {
			sol::error error = result;
			Logger::Log(Logger::ERROR, "Lua tostring failed: {}", error.what());
			return false;
		}

		auto& inputMananger = ServiceLocator::Get<InputManager>(); 
		return inputMananger.IsActionPressed(result.get<std::string>());
	});

	input.set_function("IsActionHeld", [&](sol::this_state luaState, sol::object value) -> bool{
		sol::state_view currState = {luaState};
		sol::protected_function toString = currState["tostring"];
		sol::protected_function_result result = toString(value);
		
		if (!result.valid()) {
			sol::error error = result;
			Logger::Log(Logger::ERROR, "Lua tostring failed: {}", error.what());
			return false;
		}

		auto& inputMananger = ServiceLocator::Get<InputManager>(); 
		return inputMananger.IsActionHeld(result.get<std::string>());
	});

		input.set_function("WasActionReleased", [&](sol::this_state luaState, sol::object value) -> bool{
		sol::state_view currState = {luaState};
		sol::protected_function toString = currState["tostring"];
		sol::protected_function_result result = toString(value);
		
		if (!result.valid()) {
			sol::error error = result;
			Logger::Log(Logger::ERROR, "Lua tostring failed: {}", error.what());
			return false;
		}

		auto& inputMananger = ServiceLocator::Get<InputManager>(); 
		return inputMananger.WasActionReleased(result.get<std::string>());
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

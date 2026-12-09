#pragma once

#include <sol/sol.hpp>

#include "Lua/LuaSystem.h"
#include "Lua/LuaComponentData.h"

namespace RUM {
	struct LuaLoadResult {
		std::unique_ptr<LuaSystem> system;
		std::string error;
	};

	struct LuaSchemaLoadResult {
		std::optional<LuaComponentSchema> schema;
		std::string error;
	};

	class LuaContext {
	public:
		LuaContext();

		LuaLoadResult LoadLuaSystem(std::filesystem::path path);
		LuaSchemaLoadResult LoadLuaComponent(std::filesystem::path path);

	private:

		void InitCore();
		void InitInput();
		void InitMaths();
		void InitScene();
		void InitECS();

		sol::state state;
	};
}

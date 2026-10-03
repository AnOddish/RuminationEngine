#pragma once

#include <sol/sol.hpp>

#include "Lua/LuaSystem.h"

namespace RUM {
	struct LuaLoadResult {
		std::unique_ptr<LuaSystem> system;
		std::string error;
	};

	class LuaContext {
	public:
		LuaContext();

		LuaLoadResult LoadLuaSystem(std::filesystem::path path);

	private:

		void InitCore();
		void InitMaths();
		void InitScene();
		void InitECS();

		sol::state state;
	};
}

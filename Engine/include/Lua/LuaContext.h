#pragma once

#include <sol/sol.hpp>

#include "Lua/LuaSystem.h"

namespace RUM {
	class LuaContext {
	public:
		LuaContext();

		LuaSystem* LoadLuaSystem(std::filesystem::path path);

	private:

		void InitCore();
		void InitMaths();
		void InitScene();
		void InitECS();

		sol::state state;
	};
}

#pragma once

#include <sol/sol.hpp>
namespace RUM {
	class LuaContext {
	public:
		LuaContext();

	private:

		void InitCore();
		void InitMaths();
		void InitScene();
		void InitECS();

		sol::state state;
	};
}

#pragma once

#include <memory>
#include <string>
#include <stdexcept>
#include <vector>
#include <filesystem>
#include <mutex>
#include <atomic>
#include <functional>
#include <unordered_map>
#include <variant>
#include <optional>
#include <algorithm>
#include <fstream>

#define SDL_MAIN_NOIMPL
#include <SDL3/SDL.h>

#define IMGUI_DEFINE_MATH_OPERATORS
#include <imgui.h>

#include <glm/glm.hpp>

#include <sol/sol.hpp>
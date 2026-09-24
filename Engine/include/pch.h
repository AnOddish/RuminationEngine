#pragma once

#include <memory>
#include <string>
#include <stdexcept>
#include <vector>
#include <filesystem>
#include <mutex>
#include <atomic>

#define SDL_MAIN_NOIMPL
#include <SDL3/SDL.h>

#define IMGUI_DEFINE_MATH_OPERATORS
#include <imgui.h>
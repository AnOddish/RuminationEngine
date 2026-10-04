#pragma once

#include <Core/ProjectManager.h>
#include <Lua/LuaSystem.h>

#include "Widget.h"

#include <filesystem>
#include <memory>
#include <string>
#include <vector>

class AssetViewer : public Widget {
public:
    void OnImGuiRender() override;
private:
    struct LuaSystemAsset {
        std::filesystem::path path;
        std::string name;
        std::unique_ptr<RUM::LuaSystem> preparedInstance;
    };

    std::string mLoadError;
    std::string mSystemLoadError;
    std::vector<LuaSystemAsset> mLuaSystemAssets;

    enum class AssetTabs {
        Textures, LuaComponents, LuaSystems
    };
    AssetTabs mActiveTab = AssetTabs::Textures;
};

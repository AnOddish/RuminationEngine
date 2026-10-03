#pragma once

#include "Widgets/Widget.h"

class SystemsWidget : public Widget{
public:
    void OnImGuiRender() override;

private:
    std::string mLoadError;
};
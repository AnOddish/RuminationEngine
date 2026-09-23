#pragma once

#include "Core/Application.h"

namespace RUM{
    extern Application* CreateApplication();
}

int main(int argc, char *argv[]) {
    std::unique_ptr<RUM::Application> app {RUM::CreateApplication()};
    app->Run();
    return 0;
}
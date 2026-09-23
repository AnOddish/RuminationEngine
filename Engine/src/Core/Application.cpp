#include "Core/Application.h"

#include <iostream>

using namespace RUM;

Application::Application() {
    #ifdef EDITOR
        std::cout << "Hello from Editor" << std::end;
    #else
        std::cout << "Hello from Game" << std::endl;
    #endif
}

void Application::Run(){

}
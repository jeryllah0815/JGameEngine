#include "pch.h"
#include "application.h"

int main(int argc, char** argv) 
{
    Core::Application* app = new Core::Application("My Game Engine", { argc, argv });
    app->Init();
    app->Run();
    delete app;

    return 0;
}
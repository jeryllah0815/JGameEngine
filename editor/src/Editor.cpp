#include "core.h"

int main(int argc, char** argv) 
{
    Core::Application* app = new Core::Application("JGame Editor", { argc, argv });
    
    app->Init();
    app->Run();
    
    delete app;
    return 0;
}
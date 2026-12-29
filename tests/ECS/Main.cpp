#include <iostream>

#include "ECS/TestSuites.h"

int main()
{
    Tests::ECS::RunRegistryTests();
    Tests::ECS::RunEntityTests();
    Tests::ECS::RunComponentStorageTests();
    Tests::ECS::RunQueryTests();
    Tests::ECS::RunMotionSystemTests();
    Tests::ECS::RunCommandBufferTests();
    Tests::ECS::RunEditContextTests();
    Tests::ECS::RunSceneTests();

    std::cout << "ECS regression checks passed\n";
}

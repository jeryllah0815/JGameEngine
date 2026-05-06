#pragma once

#include <memory>

// A simple macro setup for DLL exports
#ifdef CORE_BUILD_DLL
    #define CORE_API __declspec(dllexport)
#else
    #define CORE_API __declspec(dllimport)
#endif

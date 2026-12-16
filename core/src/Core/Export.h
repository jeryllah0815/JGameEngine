#pragma once

#if defined(_WIN32)
    #if defined(CORE_BUILD_DLL)
        #define CORE_API __declspec(dllexport)
    #else
        #define CORE_API __declspec(dllimport)
    #endif
#else
    #define CORE_API __attribute__((visibility("default")))
#endif
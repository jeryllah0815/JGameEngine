#pragma once
#include <cstdint> 

namespace Core
{
    using MouseCode = uint8_t; 

    namespace Mouse 
    {
        enum : MouseCode
        {
            Left    = 1, 
            Middle  = 2, 
            Right   = 3, 
            Button4 = 4, 
            Button5 = 5
        };
        
        inline uint32_t GetMask(MouseCode button) 
        { 
            if (button == 0 || button > 32)
                return 0;

            return uint32_t{1} << (button - 1); 
        }
    }
}
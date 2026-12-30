// Functions of game/interface/menus/BookMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x14125a1c0  game/interface/menus/BookMenu.cpp:152
extern unsigned __int64 appTimer_uiLastTime;
extern const float real_3f800000;
// src: reasoned name; evaluates a timed sine or cosine easing curve and records expiration.
float EvaluateTimedEasingCurve(void* object)
{
    char* state = static_cast<char*>(object);
    float start = *reinterpret_cast<float*>(state + 0x50);
    float end = start + *reinterpret_cast<float*>(state + 0x4c);
    float maximum = real_3f800000;
    bool expired = static_cast<float>(appTimer_uiLastTime) > end;
    *(state + 0x54) = expired;
    if (!expired) {
    float fraction = (static_cast<float>(appTimer_uiLastTime) - start) / (end - start);
    float value;
    if (*reinterpret_cast<unsigned int*>(state + 0x48) == 1)
        value = cosf((3.1415927410125732f - fraction * 3.1415927410125732f) * 0.5f);
    else
        value = (maximum - sinf(fraction * 3.1415927410125732f + 1.5707963705062866f)) * 0.5f;
    if (value <= maximum) {
        if (value >= 0.0f)
            return value;
        return 0.0f;
    }
    }
    return maximum;
}

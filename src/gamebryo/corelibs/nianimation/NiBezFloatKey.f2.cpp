// Functions of gamebryo/corelibs/nianimation/NiBezFloatKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x141c4b3f0  gamebryo/corelibs/nianimation/NiBezFloatKey.cpp:46
struct Pair
{
    char pad00[0x8];
    float a;        // 0x08
    float b;        // 0x0c

    bool NiFloatKey_Equal(const Pair* other) const throw();
    bool NiBezFloatKey_Equal(const Pair* other) const;
};

bool Pair::NiBezFloatKey_Equal(const Pair* key1) const
{
    if (!NiFloatKey_Equal(key1))
        return false;
    return a == key1->a && b == key1->b;
}

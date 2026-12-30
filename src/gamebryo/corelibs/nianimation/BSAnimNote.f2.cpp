// Functions of gamebryo/corelibs/nianimation/BSAnimNote in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141c47d90  gamebryo/corelibs/nianimation/BSAnimNote.cpp:117
bool NiObject_IsEqual(void* self, void* other);

struct BSAnimNote
{
    char pad[0x10];
    int type;
    float time;

    bool BSAnimNote_IsEqual(BSAnimNote* other);
};

bool BSAnimNote::BSAnimNote_IsEqual(BSAnimNote* apObject)
{
    if (NiObject_IsEqual(this, apObject) && type == apObject->type && time == apObject->time)
        return true;
    return false;
}

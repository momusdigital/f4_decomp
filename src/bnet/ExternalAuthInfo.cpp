// Functions of bnet/ExternalAuthInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x142650f00
struct Object
{
    char pad[0x10];
    char* current;      // 0x10
    char pad2[8];
    char* limit;        // 0x20
    char pad3[8];
    char fallback[1];   // 0x30
};

char* bnet_ExternalAuthInfo_GetPayload(Object* self)
{
    char* result = self->current;
    if (self->limit == result) {
        result = self->fallback;
    }
    return result;
}

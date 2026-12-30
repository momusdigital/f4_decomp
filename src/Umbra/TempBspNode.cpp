// Functions of Umbra/TempBspNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <stdlib.h>
#include <new>

// @f4 0x1428e3c40
struct C {
    unsigned char pad00;
    unsigned char pad01;
    unsigned char pad02;
    unsigned char pad03;
    unsigned short unk04;
};

unsigned short Umbra_TempBspNode_getBack(C* self)
{
    return self->unk04;
}

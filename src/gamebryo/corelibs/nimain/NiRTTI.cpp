// Functions of gamebryo/corelibs/nimain/NiRTTI in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include <float.h>

// @f4 0x141ba6400  gamebryo/corelibs/nimain/NiRTTI.cpp:23
// Private stand-in (Q5 debt): a two-pointer record.
struct NiRTTI {
    void* m_pcName;
    void* m_pkBaseRTTI;
};

// Initializes the record from the two arguments and returns it.
NiRTTI* NiRTTI_ctor(NiRTTI* self, void* pcName, void* pkBaseRTTI)
{
    self->m_pcName = pcName;
    self->m_pkBaseRTTI = pkBaseRTTI;
    return self;
}

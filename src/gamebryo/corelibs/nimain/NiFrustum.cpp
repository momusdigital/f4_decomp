// Functions of gamebryo/corelibs/nimain/NiFrustum in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <stddef.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include <intrin.h>
#include "shared/NiFrustum.h"

// @f4 0x141bae200  gamebryo/corelibs/nimain/NiFrustum.cpp:32
// src: REASONED initializes selected object fields from the argument and defaults.
uint8_t* InitializeFieldsFromArgumentAt18And0And8And10(uint8_t* fields, uint8_t bOrtho) {
    fields[24] = bOrtho;
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    return fields;
}

// @f4 0x141bae220  gamebryo/corelibs/nimain/NiFrustum.cpp:45

NiFrustum* NiFrustum_ctor_float(NiFrustum* object, float fLeft, float fRight, float fTop, float fBottom, float fNear, float fFar, bool bOrtho)
{
    object->m_fLeft = fLeft;
    object->m_fRight = fRight;
    object->m_fTop = fTop;
    object->m_fBottom = fBottom;
    object->m_fNear = fNear;
    object->m_fFar = fFar;
    object->m_bOrtho = bOrtho;
    return object;
}

// Functions of Havok/behavior/utilities/classes/reflections/hkbCustomTestGeneratorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x141dee200  Havok/behavior/utilities/classes/reflections/hkbCustomTestGeneratorReflection.cpp:2439

struct hkbCustomTestGeneratorSimpleTypes
{
    hkbCustomTestGeneratorSimpleTypes(hkFinishLoadedObjectFlag flag);
    unsigned char m_data[256];
};

// src: PC_PDB_2019 0x141dee200
const void* getVtablehkbCustomTestGeneratorSimpleTypes()
{
    union
    {
        void* ptr;
        char buf[sizeof(hkbCustomTestGeneratorSimpleTypes)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buf) hkbCustomTestGeneratorSimpleTypes(f);
    return u.ptr;
}

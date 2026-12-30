// Functions of Havok/common/scenedata/attributes/hkxAttribute in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <new>
#include <intrin.h>
#include "havok_base.h"

// @f4 0x141ab8490  Havok/common/scenedata/attributes/hkxAttribute.cpp:12
struct hkxAttribute;

struct hkxAttribute
{
    uint8_t pad0[0x8];
    hkReferencedObject* m_value; // +0x8
};

void hkStringPtr_ctor(void*);

void* hkxAttribute_ctor(hkxAttribute* apArg1)
{
    hkStringPtr_ctor(apArg1);
    apArg1->m_value = 0;
    return apArg1;
}

// @f4 0x141ab84c0  Havok/common/scenedata/attributes/hkxAttribute.cpp:17
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void*);

void* hkxAttribute_ctor_hkFinishLoadedObjectFlag(void* apArg1)
{
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(apArg1);
    return apArg1;
}

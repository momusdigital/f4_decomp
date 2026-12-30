// Functions of bsshader/BSLODMultiIndexTriShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <new>

// @f4 0x1428dd2a0  bsshader/BSLODMultiIndexTriShape.cpp:34
namespace ns_BSLODMultiIndexTriShape_CopyMembers {
class NiCloningProcess;

class BSMultiIndexTriShape
{
public:
    void CopyMembers(BSMultiIndexTriShape* pkDest, NiCloningProcess& kCloning);

    char pad[496];
};

class BSLODMultiIndexTriShape : public BSMultiIndexTriShape
{
public:
    void CopyMembers(BSLODMultiIndexTriShape* pkDest, NiCloningProcess& kCloning);

    unsigned int uiNumPrimitivesA[3][2];
};

// src: PC_PDB_2019 0x1428dd2a0
void BSLODMultiIndexTriShape::CopyMembers(BSLODMultiIndexTriShape* pkDest, NiCloningProcess& kCloning)
{
    BSMultiIndexTriShape::CopyMembers(pkDest, kCloning);
    for (int j = 0; j < 2; j++)
    {
        for (int i = 0; i < 3; i++)
            pkDest->uiNumPrimitivesA[i][j] = uiNumPrimitivesA[i][j];
    }
}
}   // namespace ns_BSLODMultiIndexTriShape_CopyMembers

// @f4 0x1428dd300  bsshader/BSLODMultiIndexTriShape.cpp:75
namespace ns_BSLODMultiIndexTriShape_ctor_BSMeshLODTriShape {
extern uint8_t BSLODMultiIndexTriShape_vftable;
extern __declspec(thread) uint32_t etMemContextS;
uint8_t BSMultiIndexTriShape_ctor_BSTriShape(uint8_t *, uint8_t *);


class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
uint8_t * BSLODMultiIndexTriShape_ctor_BSMeshLODTriShape(uint8_t *self,uint8_t *apTriShape,uint32_t *apNumIndices)
{

    BSMultiIndexTriShape_ctor_BSTriShape(self,apTriShape);
    *(uint8_t ***)self = (uint8_t **)(&BSLODMultiIndexTriShape_vftable);
    MemoryContextScope ctx0(0x24);
    *(uint32_t *)(self + 0x1f0) = *(uint32_t *)(apTriShape + 0x170);
    *(uint32_t *)(self + 500) = *apNumIndices;
    *(uint32_t *)(self + 0x1f8) = *(uint32_t *)(apTriShape + 0x174);
    *(uint32_t *)(self + 0x1fc) = apNumIndices[1];
    *(uint32_t *)(self + 0x200) = *(uint32_t *)(apTriShape + 0x178);
    *(uint32_t *)(self + 0x204) = apNumIndices[2];
    self[0x158] = (uint8_t)0x6;
    return self;
}
}   // namespace ns_BSLODMultiIndexTriShape_ctor_BSMeshLODTriShape

// @f4 0x1428dd3b0  bsshader/BSLODMultiIndexTriShape.cpp:90
namespace ns_BSLODMultiIndexTriShape_ctor {
struct BSLODMultiIndexTriShape
{
	void** pVtable;
	char pad08[0x150];
	volatile unsigned char u158;
	char pad159[0x97];
	volatile unsigned __int64 u1f0;
	volatile unsigned __int64 u1f8;
	volatile unsigned __int64 u200;
};
void BSMultiIndexTriShape_ctor(BSLODMultiIndexTriShape* apThis);
extern void* BSLODMultiIndexTriShape_vftable[];

BSLODMultiIndexTriShape* BSLODMultiIndexTriShape_ctor(BSLODMultiIndexTriShape* apThis)
{
	BSMultiIndexTriShape_ctor(apThis);
	apThis->u158 = 6;
	apThis->pVtable = BSLODMultiIndexTriShape_vftable;
	apThis->u1f0 = 0;
	apThis->u1f8 = 0;
	apThis->u200 = 0;
	return apThis;
}
}   // namespace ns_BSLODMultiIndexTriShape_ctor

// @f4 0x1428dd400  bsshader/BSLODMultiIndexTriShape.cpp:174
namespace ns_BSLODMultiIndexTriShape_GetRenderableTris {
class BSLODMultiIndexTriShape;
void BSLODMultiIndexTriShape_GetNumPrimitivesAtLodMode(void*, void*, int);

void BSLODMultiIndexTriShape_GetRenderableTris(BSLODMultiIndexTriShape* apArg1, void* auiLODMode)
{
    BSLODMultiIndexTriShape_GetNumPrimitivesAtLodMode(apArg1, auiLODMode, 0);
}
}   // namespace ns_BSLODMultiIndexTriShape_GetRenderableTris

// @f4 0x1428dd410  bsshader/BSLODMultiIndexTriShape.cpp:186
struct ChannelSet {
    uint32_t BSLODMultiIndexTriShape_GetNumPrimitivesAtLodMode(uint32_t channel, uint32_t mask);
    bool BSLODMultiIndexTriShape_GetRenderable(uint32_t first, uint32_t second, uint32_t mask, bool checkSecond);
};

// True when either channel matches the mask.
bool ChannelSet::BSLODMultiIndexTriShape_GetRenderable(uint32_t first, uint32_t second, uint32_t mask, bool checkSecond) {
    bool firstMatch = BSLODMultiIndexTriShape_GetNumPrimitivesAtLodMode(first, mask) != 0;
    bool secondMatch = checkSecond;
    if (checkSecond) {
        secondMatch = BSLODMultiIndexTriShape_GetNumPrimitivesAtLodMode(second, mask) != 0;
    }
    return firstMatch || secondMatch;
}

// @f4 0x1428dd5a0  bsshader/BSLODMultiIndexTriShape.cpp:150
int BSLODMultiIndexTriShape_GetStartIndex(__int64 obj, int value, int value2)
{
    unsigned int value4;
    unsigned int value5;
    unsigned int value6;
    unsigned int value7;
    __int64 value8;
    unsigned int value9;
    __int64 value10;
    unsigned int value11;
    __int64 cursor;
    __int64 value12;
    __int64 count;
    unsigned int value3 = 0;
    if ((value & (unsigned int)128) > 0) {
        value4 = (unsigned int)value & -129;
        value5 = value3;
        value6 = value3;
        value7 = value3;
        value8 = value3;
        if ((int)value4 >= 2) {
            value9 = value4 + -2;
            value10 = (__int64)(unsigned int)value2 + 126;
            value11 = value9 >> 1;
            cursor = obj + (value10 << 2);
            value12 = value11 + 1;
            count = (unsigned int)value12;
            value7 = (unsigned int)value12 + (unsigned int)value12;
            value8 = value12 + value12;
            do {
                value5 += *(int*)(cursor - 8);
                value6 += *(int*)cursor;
                cursor += 16;
                --count;
            } while (count != 0);
        }
        if (value7 < value4) {
            value3 = *(int*)(obj + ((unsigned int)value2 + (value8 << 1)) * 4 + 496);
        }
        value3 += value6 + value5;
    }
    return value3 + (value3 << 1);
}

// @f4 0x1428dd640  bsshader/BSLODMultiIndexTriShape.cpp:122
namespace ns_BSLODMultiIndexTriShape_GetNumPrimitivesAtLodMode {
struct Pad64 {
    uint64_t a, b, c, d, e, f, g, h;
};

class BSMultiIndexTriShape {
public:
    Pad64 p000;
    Pad64 p040;
    Pad64 p080;
    Pad64 p0c0;
    Pad64 p100;
    Pad64 p140;
    Pad64 p180;
    uint64_t p1c0;
    uint64_t p1c8;
    uint64_t p1d0;
    uint64_t p1d8;
    uint64_t p1e0;
    uint64_t p1e8;
};

class BSLODMultiIndexTriShape : public BSMultiIndexTriShape {
public:
    unsigned int uiNumPrimitivesA[3][2];

    unsigned int GetNumPrimitivesAtLodMode(unsigned int auiLODMode, unsigned int auiMaterial) const;
};

// src: PC_PDB_2019 0x1428dd640
unsigned int BSLODMultiIndexTriShape::GetNumPrimitivesAtLodMode(unsigned int auiLODMode, unsigned int auiMaterial) const
{
    unsigned int uiNumPrimitives = 0;
    if ((auiLODMode & 0x80) > 0) {
        uiNumPrimitives = uiNumPrimitivesA[auiLODMode & ~0x80][auiMaterial];
    } else {
        for (unsigned int i = 0; i < auiLODMode; ++i) {
            uiNumPrimitives += uiNumPrimitivesA[i][auiMaterial];
        }
    }
    return uiNumPrimitives;
}
}   // namespace ns_BSLODMultiIndexTriShape_GetNumPrimitivesAtLodMode

// @f4 0x1428dd700
struct AlignedResource;
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSMultiIndexTriShape_dtor(AlignedResource* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

AlignedResource* BSLODMultiIndexTriShape_scalar_deleting_dtor(AlignedResource* resource, uint32_t flags)
{
    BSMultiIndexTriShape_dtor(resource);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, true);
    }
    return resource;
}

// @f4 0x1428dd760  bsshader/BSLODMultiIndexTriShape.h:35
class NiRTTI;
class BSLODMultiIndexTriShape;
extern const NiRTTI BSLODMultiIndexTriShape_ms_RTTI;

// src: RTTI identifies the receiver of BSLODMultiIndexTriShape_GetRTTI_2. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSLODMultiIndexTriShape_GetRTTI(const BSLODMultiIndexTriShape*)
{
    return &BSLODMultiIndexTriShape_ms_RTTI;
}

// @f4 0x142b502d0  bsshader/BSLODMultiIndexTriShape.cpp:26
namespace ns_init_BSLODMultiIndexTriShape_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSLODMultiIndexTriShape_ms_RTTI;
extern TypeInfo BSMultiIndexTriShape_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSLODMultiIndexTriShape type by name.  src: STRING "BSLODMultiIndexTriShape"
void init_BSLODMultiIndexTriShape_ms_RTTI()
{
    NiRTTI_ctor(&BSLODMultiIndexTriShape_ms_RTTI, "BSLODMultiIndexTriShape", &BSMultiIndexTriShape_ms_RTTI);
}
}   // namespace ns_init_BSLODMultiIndexTriShape_ms_RTTI

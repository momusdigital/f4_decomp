// Functions of bspathfinding/BSNavmeshObstacleData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSTArray_inst.h"
#include "types/BSNavmeshCoverEdge.h"

// @f4 0x1424fae00  bspathfinding/BSNavmeshObstacleData.cpp:41
// src: PC_PDB_2019 0x1424fae00
extern "C" {
    extern long NiRefObject_ms_uiObjects;
    void BSTArrayHeapAllocator_ctor(void*);
    void BSTArrayBase_ctor(void*);
}
class NiRefObject {
public:
    NiRefObject() throw() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    virtual void UnknownVirtual();
    volatile unsigned int m_uiRefCount;
};
typedef BSTArray<void*, BSTArrayHeapAllocator> NavArray;

struct FieldsBase {
    void* pColObj;
    void* spCoverData;
    char pad20[0x110 - 0x20];
    unsigned __int64 iLastUpdateTime;
    unsigned int SourceFormID;
    float SourceScale;
    bool bActive;
    bool bExterior;
    bool bExternallyControlled;
    char pad123[5];
    void zeroInit() {
        pColObj = 0; spCoverData = 0; iLastUpdateTime = 0;
        SourceFormID = 0xffffffff; SourceScale = 1.0f;
        bActive = true; bExterior = true; bExternallyControlled = false;
    }
};
struct NavBase {
    NavArray arr;
    void* sp3DNode;
};
class BSNavmeshObstacleData : public NiRefObject, public FieldsBase, public NavBase {
public:
    BSNavmeshObstacleData(); // src: PC_PDB_2019 0x1424fae00
    virtual ~BSNavmeshObstacleData();
    virtual void UnknownVirtual();
};
BSNavmeshObstacleData::BSNavmeshObstacleData() {
    NavArray* nav = &arr;
    zeroInit();
    BSTArrayHeapAllocator_ctor(nav);
    BSTArrayBase_ctor((char*)nav + 0x10);
    sp3DNode = 0;
    (void)nav;
}

// @f4 0x1424faea0  bspathfinding/BSNavmeshObstacleData.cpp:47
namespace ns_BSNavmeshObstacleData_dtor {
struct BSNavmeshObstacleData;
struct BSDynamicTriShape;
struct BSNavmeshObstacleCoverData;
struct bhkNPCollisionObject;

struct BSNavmeshObstacleData
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    bhkNPCollisionObject* pColObj; // +0x10
    BSNavmeshObstacleCoverData* spCoverData; // +0x18
    uint8_t pad20[0x108];
    void* Navmeshes_pBuffer; // +0x128
    uint8_t pad130[0x8];
    int Navmeshes_iSize; // +0x138
    uint8_t pad13c[0x4];
    BSDynamicTriShape* sp3DNode; // +0x140
};

struct BSDynamicTriShape
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};

struct BSNavmeshObstacleCoverData
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};

struct bhkNPCollisionObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int NiRefObject_ms_uiObjects;
extern unsigned char NiRefObject_vftable[];
extern unsigned char BSNavmeshObstacleData_vftable[];
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

void* BSNavmeshObstacleData_dtor(BSNavmeshObstacleData* apArg1)
{
    apArg1->m0 = BSNavmeshObstacleData_vftable;
    if (apArg1->sp3DNode != 0)
    {
        BSDynamicTriShape* value = apArg1->sp3DNode;
        long count0 = _InterlockedDecrement((long*)&apArg1->sp3DNode->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis();
        }
    }
    if (apArg1->Navmeshes_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->Navmeshes_pBuffer);
        apArg1->Navmeshes_iSize = 0;
    }
    BSTArrayBase_dtor(&apArg1->Navmeshes_iSize);
    BSTArrayHeapAllocator_dtor(&apArg1->Navmeshes_pBuffer);
    if (apArg1->spCoverData != 0)
    {
        BSNavmeshObstacleCoverData* value6 = apArg1->spCoverData;
        if (_InterlockedDecrement((long*)&apArg1->spCoverData->m_uiRefCount) == 0)
        {
            value6->DeleteThis();
        }
    }
    if (apArg1->pColObj != 0)
    {
        bhkNPCollisionObject* value8 = apArg1->pColObj;
        if (_InterlockedDecrement((long*)&apArg1->pColObj->m_uiRefCount) == 0)
        {
            value8->DeleteThis();
        }
    }
    apArg1->m0 = NiRefObject_vftable;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
    return NiRefObject_vftable;
}
}   // namespace ns_BSNavmeshObstacleData_dtor

// @f4 0x1424fb0e0  bspathfinding/BSNavmeshObstacleData.cpp:77
namespace ns_BSNavmeshObstacleCoverData_ctor {
extern long NiRefObject_ms_uiObjects;

void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();

class NiRefObject
{
public:
    NiRefObject()
    {
        m_uiRefCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }
    virtual ~NiRefObject();

    long m_uiRefCount;
};


class CoverEdgeStorage
{
public:
    CoverEdgeStorage()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BSNavmeshObstacleCoverData : public NiRefObject
{
public:
    BSNavmeshObstacleCoverData();
    virtual ~BSNavmeshObstacleCoverData();

    CoverEdgeStorage CoverEdgeArray;
    unsigned int uiFlags;
};

// src: PC_PDB_2019 0x1424fb0e0
BSNavmeshObstacleCoverData::BSNavmeshObstacleCoverData() : uiFlags(0)
{
}
}   // namespace ns_BSNavmeshObstacleCoverData_ctor

// @f4 0x1424fb1b0  bspathfinding/BSNavmeshObstacleData.cpp:89
namespace ns_BSNavmeshObstacleCoverData_AddCoverEdge {
// Records an entry of the given kind: marks the kind's bit in the mask (+0x28) and appends the 8-byte value to the
// entry array (+0x10). Real names unknown.

class EntryArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void push_back(void* const& value)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(void*));
        if (index != (uint32_t)-1)
            ::new ((void*)&((void**)data)[index]) (void*)(value);
    }
};

struct Recorder
{
    void Record(uint32_t kind, void* const& value);

    char unk00[0x10];
    EntryArray entries;   // 10
    uint32_t kindMask;             // 28
};

void Recorder::Record(uint32_t auiEdgeIndex, void* const& arCoverEdge)
{
    kindMask |= 1 << auiEdgeIndex;
    entries.push_back(arCoverEdge);
}
}   // namespace ns_BSNavmeshObstacleCoverData_AddCoverEdge

// @f4 0x1424fb230  bspathfinding/BSNavmeshObstacleData.cpp:98
namespace ns_BSNavmeshObstacleCoverData_QCoverEdge {
struct BSNavmeshObstacleCoverData
{
    uint64_t* BSNavmeshObstacleCoverData_QCoverEdge(uint32_t index) const;

    uint8_t unk00[0x10];
    uint64_t* CoverEdgeArray_pBuffer; // 0x10
};

// The address of the item at the index.
uint64_t* BSNavmeshObstacleCoverData::BSNavmeshObstacleCoverData_QCoverEdge(uint32_t auiIndex) const
{
    return &CoverEdgeArray_pBuffer[auiIndex];
}
}   // namespace ns_BSNavmeshObstacleCoverData_QCoverEdge

// @f4 0x1424fb380  bspathfinding/BSNavmeshObstacleData.h:66
namespace ns_BSNavmeshObstacleData_operator_delete {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSNavmeshObstacleData_operator_delete(void* ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, true);
}
}   // namespace ns_BSNavmeshObstacleData_operator_delete

// @f4 0x1424fb3c0
namespace ns_BSNavmeshObstacleCoverData_scalar_deleting_dtor {
struct BSNavmeshObstacleCoverData;

struct BSNavmeshObstacleCoverData
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* CoverEdgeArray_pBuffer; // +0x10
    uint8_t pad18[0x8];
    int CoverEdgeArray_iSize; // +0x20
};


extern int MemoryManager_Instance_uiinitFence;
extern int NiRefObject_ms_uiObjects;
extern unsigned char NiRefObject_vftable[];
extern unsigned char BSNavmeshObstacleCoverData_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*, int);
void* BSTArrayHeapAllocator_dtor(void*);

void* BSNavmeshObstacleCoverData_scalar_deleting_dtor(BSNavmeshObstacleCoverData* apArg1, int apArg2)
{
    apArg1->m0 = BSNavmeshObstacleCoverData_vftable;
    if ((&apArg1->CoverEdgeArray_pBuffer)[0] != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->CoverEdgeArray_pBuffer, apArg2);
        apArg1->CoverEdgeArray_iSize = 0;
    }
    BSTArrayBase_dtor(&apArg1->CoverEdgeArray_iSize);
    BSTArrayHeapAllocator_dtor(&apArg1->CoverEdgeArray_pBuffer);
    apArg1->m0 = NiRefObject_vftable;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSNavmeshObstacleCoverData_scalar_deleting_dtor

// @f4 0x1424fb460
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void BSNavmeshObstacleData_dtor(void*, int);

void* BSNavmeshObstacleData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSNavmeshObstacleData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}

// @f4 0x142b3a5f0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BSNavmeshObstacleData {
extern float DEG_TO_RAD_BSNavmeshObstacleData;
extern float DEG_1_BSNavmeshObstacleData;

void init_DEG_1_BSNavmeshObstacleData()
{
    DEG_1_BSNavmeshObstacleData = DEG_TO_RAD_BSNavmeshObstacleData;
}
}   // namespace ns_init_DEG_1_BSNavmeshObstacleData

// @f4 0x142b3a610  bspathfinding/BSNavmeshObstacleData.cpp:29
extern float DEG_1_BSNavmeshObstacleData;
extern float real_40a00000;
extern float OBSTACLE_MIN_ANGLE_DELTA;

void init_OBSTACLE_MIN_ANGLE_DELTA()
{
	OBSTACLE_MIN_ANGLE_DELTA = real_40a00000 * DEG_1_BSNavmeshObstacleData;
}

// @f4 0x142b3a630  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BSNavmeshObstacleData {
extern float real_3f800000;
extern float fHk2BSScaleSC_BSNavmeshObstacleData;
extern float fBS2HkScaleSC_BSNavmeshObstacleData;

void init_bhkConvert_fBS2HkScaleSC_BSNavmeshObstacleData()
{
	fBS2HkScaleSC_BSNavmeshObstacleData = real_3f800000 / fHk2BSScaleSC_BSNavmeshObstacleData;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BSNavmeshObstacleData

// @f4 0x142b3a650  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_BSNavmeshObstacleData;
extern float vBS2HkScaleSC_BSNavmeshObstacleData;
extern float vBS2HkScaleSC_m128_f32_1_BSNavmeshObstacleData;
extern float vBS2HkScaleSC_m128_f32_2_BSNavmeshObstacleData;

void init_bhkConvert_vBS2HkScaleSC_BSNavmeshObstacleData()
{
	vBS2HkScaleSC_BSNavmeshObstacleData = fBS2HkScaleSC_BSNavmeshObstacleData;
	vBS2HkScaleSC_m128_f32_1_BSNavmeshObstacleData = fBS2HkScaleSC_BSNavmeshObstacleData;
	vBS2HkScaleSC_m128_f32_2_BSNavmeshObstacleData = fBS2HkScaleSC_BSNavmeshObstacleData;
}

// @f4 0x142b3a680  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BSNavmeshObstacleData {
extern float fHk2BSScaleSC_BSNavmeshObstacleData;
extern float vHk2BSScaleSC_BSNavmeshObstacleData;
extern float vHk2BSScaleSC_m128_f32_1_BSNavmeshObstacleData;
extern float vHk2BSScaleSC_m128_f32_2_BSNavmeshObstacleData;

void init_bhkConvert_vHk2BSScaleSC_BSNavmeshObstacleData()
{
	vHk2BSScaleSC_BSNavmeshObstacleData = fHk2BSScaleSC_BSNavmeshObstacleData;
	vHk2BSScaleSC_m128_f32_1_BSNavmeshObstacleData = fHk2BSScaleSC_BSNavmeshObstacleData;
	vHk2BSScaleSC_m128_f32_2_BSNavmeshObstacleData = fHk2BSScaleSC_BSNavmeshObstacleData;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BSNavmeshObstacleData

// Functions of shared/distantterrain/BGSTerrainVisibilityData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "shared/OwnerStandIn.h"
#include "types/BGSTerrainVisibilityData.h"
#include "types/BGSTerrainManager.h"
#include "types/BGSTerrainChunk.h"
#include "types/BGSDistantObjectBlock.h"
#include "types/BGSDistantTreeBlock.h"
#include "types/BSBitFieldHeapAllocator.h"

// @f4 0x1407cb1a0  shared/distantterrain/BGSTerrainVisibilityData.cpp:21
void* BGSTerrainVisibilityData_ctor_BSBitField(void** self, void* value) { *self = value; return self; }

// @f4 0x1407cb1b0  shared/distantterrain/BGSTerrainVisibilityData.cpp:26
namespace ns_BGSTerrainVisibilityData_ctor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

// MemoryManager's singleton allocator block and its initialization fence. // src: PDB 1.10.155
extern void MemoryManager_UpdateInitState(unsigned char* aBuffer, unsigned* apFence);                  // MemoryManager::UpdateInitState
extern void* MemoryManager_Allocate(void* aPool, unsigned aBytes, unsigned aFlags, bool aZero); // MemoryManager::Allocate
extern void* BSBitField_BSBitFieldHeapAllocator_ctor_BGSTerrainVisibilityData(void* apDest, void* apSource);                             // BSBitField copy constructor

struct BSBitField; // BSBitField<BSBitFieldHeapAllocator> // src: PDB 1.10.155


// BGSTerrainVisibilityData::BGSTerrainVisibilityData // src: PDB 1.10.155
BGSTerrainVisibilityData* BGSTerrainVisibilityData_ctor(BGSTerrainVisibilityData* apThis,
                                       BGSTerrainVisibilityData* apVisibilityData)
{
    if (apVisibilityData == nullptr || apVisibilityData->pVisData == nullptr)
    {
        *apThis = BGSTerrainVisibilityData();
        return apThis;
    }
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    BSBitField* allocated = (BSBitField*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x18, 0, false);
    apThis->pVisData = allocated
        ? BSBitField_BSBitFieldHeapAllocator_ctor_BGSTerrainVisibilityData(allocated, apVisibilityData->pVisData)
        : allocated;
    return apThis;
}
}   // namespace ns_BGSTerrainVisibilityData_ctor

// @f4 0x1407cb250  shared/distantterrain/BGSTerrainVisibilityData.cpp:33
namespace ns_BGSTerrainVisibilityData_dtor {
// src: reasoned name
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void* manager, uint32_t* state);

// The heap-backed array that is released here.  src: reasoned name
struct HeapArray {
    BSTArrayHeapAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x10
};

// The owner of the optional array.  src: reasoned name
struct BGSTerrainVisibilityData {
    HeapArray* pVisData;   // +0x00
};

// Frees the owner's array and its storage.
void BGSTerrainVisibilityData_dtor(BGSTerrainVisibilityData* self)
{
    HeapArray* array = self->pVisData;
    if (array == NULL)
        return;

    if (array->base.size > 1) {
        void* data = array->allocator.data;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(data, false);
        memset(&array->allocator, 0, sizeof(array->allocator));
    }

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(array, false);
}
}   // namespace ns_BGSTerrainVisibilityData_dtor

// @f4 0x1407cb2f0  shared/distantterrain/BGSTerrainVisibilityData.cpp:49
namespace ns_BGSTerrainVisibilityData_QVisible {
namespace BGSBtrDB { struct DBTraits; }
namespace BGSBtoDB { struct DBTraits; }
namespace BGSBttDB { struct DBTraits; }

namespace BSResource {
template <class Traits> class EntryDB;
template <class Traits, class DB> struct EntryDBTraits { struct CArgs; };
template <class Resource, class Args> class Entry;
template <class EntryType, class DB> class RHandleType {
    EntryType* entry;
};
}

template <class Resource, class Traits> struct TerrainResource {
    typedef BSResource::EntryDB<Traits> DB;
    typedef typename BSResource::EntryDBTraits<Traits, DB>::CArgs Args;
    typedef BSResource::RHandleType<BSResource::Entry<Resource*, Args>, DB> Handle;
};
typedef TerrainResource<BGSTerrainChunk, BGSBtrDB::DBTraits>::Handle TerrainHandle;
typedef TerrainResource<BGSDistantObjectBlock, BGSBtoDB::DBTraits>::Handle ObjectHandle;
typedef TerrainResource<BGSDistantTreeBlock, BGSBttDB::DBTraits>::Handle TreeHandle;

class BGSTerrainNode {
public:
    enum NodeState {
        TerrainUnloaded = 0x2, TerrainAttached = 0x4,
        ObjectsUnloaded = 0x20, ObjectsAttached = 0x80, ObjectsMapOnly = 0x100
    };

    BGSTerrainManager* manager;
    TerrainHandle terrain;
    ObjectHandle objects;
    TreeHandle trees;
    TerrainHandle mapTerrain;
    ObjectHandle mapObjects;
    BGSTerrainNode* children;
    BGSTerrainNode* parent;
    unsigned int state;
    unsigned int visibilityIndex;
    short cellX;
    short cellY;
    float fFade;

    BGSTerrainNode* GetChild(unsigned int index) const {
        return children ? &children[index] : 0;
    }
    bool HasState(NodeState flag) const { return (state & flag) != 0; }
};


template <class Allocator> class BSBitField : private Allocator {
    union {
        unsigned int localWord;
        unsigned int* words;
    };
    unsigned int wordCount;
    unsigned int GetWord(unsigned int index) const {
        if (index < wordCount) {
            if (wordCount == 1)
                return localWord;
            return words[index];
        }
        return 0;
    }
public:
    bool Test(unsigned int index) const {
        unsigned int word = index / 32;
        unsigned int bit = index % 32;
        return (GetWord(word) & (1u << bit)) != 0;
    }
};

class BGSTerrainVisibilityData {
    BSBitField<BSBitFieldHeapAllocator>* visibleNodes;
public:
    bool QVisible(BGSTerrainNode* node) const;
};

// src: PC_PDB_2019 0x1407cb2f0
bool BGSTerrainVisibilityData::QVisible(BGSTerrainNode* apNode) const {
    if (visibleNodes)
        return visibleNodes->Test(apNode->visibilityIndex);
    return true;
}
}   // namespace ns_BGSTerrainVisibilityData_QVisible

// @f4 0x1407cb350  shared/distantterrain/BGSTerrainVisibilityData.cpp:38
namespace ns_BGSTerrainVisibilityData_SetVisible {
class BGSTerrainNode;
struct BSBitField {
    uint64_t unk00;
    union {
        uint32_t uiSingle;
        uint32_t* puiData;
    };
    uint32_t uiSize;
};

class BGSTerrainVisibilityData {
public:
    void BGSTerrainVisibilityData_SetVisible(BGSTerrainNode* apNode, bool abVisible);
    BSBitField* pVisData;
};

void BGSTerrainVisibilityData::BGSTerrainVisibilityData_SetVisible(BGSTerrainNode* apNode, bool abVisible)
{
    BSBitField* vis = pVisData;
    if (vis) {
        uint32_t nodeID = *(uint32_t*)((char*)apNode + 0x44);
        uint32_t index = nodeID >> 5;
        uint32_t bit = nodeID & 0x1f;
        if (index < vis->uiSize) {
            uint32_t* bits;
            if (vis->uiSize == 1) {
                bits = &vis->uiSingle;
            } else {
                bits = &vis->puiData[index];
            }
            if (abVisible) {
                *bits |= 1u << bit;
            } else {
                *bits &= ~(1u << bit);
            }
        }
    }
}
}   // namespace ns_BGSTerrainVisibilityData_SetVisible

// @f4 0x1407cb4a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSTerrainVisibilityData_lambda_319456fe_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSTerrainVisibilityData_lambda_319456fe_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSTerrainVisibilityData_lambda_319456fe_operator_call

// @f4 0x1407cb590  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSTerrainVisibilityData_lambda_a57482d8_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSTerrainVisibilityData_lambda_a57482d8_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSTerrainVisibilityData_lambda_a57482d8_operator_call

// @f4 0x1407cb5b0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSTerrainVisibilityData_lambda_a57482d8_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}

// @f4 0x1407cb620  bscore/bsbitfield.h:121
namespace ns_BSBitField_BSBitFieldHeapAllocator_ctor_BGSTerrainVisibilityData {
struct ArrayCopy {
    void* unk00;
    union {
        void* data;
        uint32_t inlineValue;
    };
    uint32_t count;
};

void BSBitFieldHeapAllocator_Allocate(ArrayCopy* array, uint32_t count);

ArrayCopy* BSBitField_BSBitFieldHeapAllocator_ctor_BGSTerrainVisibilityData(ArrayCopy* dest, const ArrayCopy* aOther)
{
    dest->unk00 = 0;
    dest->data = 0;
    uint32_t count = aOther->count;
    dest->count = count;
    if (count > 1) {
        BSBitFieldHeapAllocator_Allocate(dest, count);
        void* buffer = dest->unk00;
        uint32_t byteCount = dest->count * 4;
        dest->data = buffer;
        memcpy_s(buffer, byteCount, aOther->data, byteCount);
        return dest;
    }
    dest->inlineValue = aOther->inlineValue;
    return dest;
}
}   // namespace ns_BSBitField_BSBitFieldHeapAllocator_ctor_BGSTerrainVisibilityData

// @f4 0x1407cb690  bscore/bsbitfield.h:95
namespace ns_BSBitField_BSBitFieldHeapAllocator_ctor_uint {
uint64_t BSBitFieldHeapAllocator_Allocate(uint64_t, uint32_t);

uint64_t BSBitField_BSBitFieldHeapAllocator_ctor_uint(uint64_t self, uint64_t auiSize)
{
    *reinterpret_cast<uint64_t*>(self) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(self + 0x10) = ((static_cast<uint32_t>(auiSize) + 0x1f) >> 5);
    if (((static_cast<uint32_t>(auiSize) + 0x1f) >> 5) <= 1) {
        return self;
    }
    BSBitFieldHeapAllocator_Allocate(self, ((static_cast<uint32_t>(auiSize) + 0x1f) >> 5));
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(self);
    *reinterpret_cast<uint64_t*>(self + 0x8) = value5;
    return self;
}
}   // namespace ns_BSBitField_BSBitFieldHeapAllocator_ctor_uint

// @f4 0x1407cb6e0  bscore/bsbitfield.h:129
namespace ns_BSBitField_BSBitFieldHeapAllocator_dtor {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);

void BSBitField_BSBitFieldHeapAllocator_dtor(Object* apThis)
{
	if (apThis->u10 > 1)
	{
	unsigned __int64 v0 = apThis->u0;
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)v0, false);
	apThis->u0 = 0;
	apThis->u8 = 0;
	}
}
}   // namespace ns_BSBitField_BSBitFieldHeapAllocator_dtor

// @f4 0x1407cb780
namespace ns_BSBitField_BSBitFieldHeapAllocator_scalar_deleting_dtor {
extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(uint64_t* manager, int* state);

struct Holder {
    void* data;
    void* unk08;
    uint32_t count;
};

Holder* BSBitField_BSBitFieldHeapAllocator_scalar_deleting_dtor(Holder* holder, uint32_t flags)
{
    if (holder->count > 1)
    {
        void* data = holder->data;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(data, false);
        holder->data = 0;
        holder->unk08 = 0;
    }
    if ((uint8_t)flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(holder, false);
    }
    return holder;
}
}   // namespace ns_BSBitField_BSBitFieldHeapAllocator_scalar_deleting_dtor

// @f4 0x1407cb910  bscore/bsbitfield.h:171
namespace ns_BSBitField_BSBitFieldHeapAllocator_CopyArray {
// src: PC_PDB_2019 0x1407cb910

class BSBitFieldHeapAllocator {
public:
    void* block;
    void Allocate(uint32_t count);
};

union BitFieldData {
    uint32_t bits[2];
    void* block;
};

template <class Allocator>
class BSBitField : public Allocator {
    BitFieldData data;
    uint32_t uiArraySize;

    void CopyArray(const BSBitField& arOther);
};

void BSBitField<BSBitFieldHeapAllocator>::CopyArray(const BSBitField& arOther) {
    const uint32_t count = arOther.uiArraySize;
    uiArraySize = count;
    if (count > 1) {
        Allocate(count);
        void* const dest = block;
        const uint32_t byteCount = uiArraySize * 4;
        data.block = dest;
        memcpy_s(dest, byteCount, arOther.data.block, byteCount);
    } else {
        data.bits[0] = arOther.data.bits[0];
    }
}
}   // namespace ns_BSBitField_BSBitFieldHeapAllocator_CopyArray

// @f4 0x1407cb970  bscore/bsbitfield.h:71
namespace ns_BSBitFieldHeapAllocator_Deallocate {
class BSBitFieldHeapAllocator;
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSBitFieldHeapAllocator_Deallocate(BSBitFieldHeapAllocator* apArg1)
{
    void* lValue = *(void**)apArg1;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, lValue, 0);
    *(void**)apArg1 = 0;
}
}   // namespace ns_BSBitFieldHeapAllocator_Deallocate

// @f4 0x1407cb9c0  bscore/bsbitfield.h:158
namespace ns_BSBitField_BSBitFieldHeapAllocator_DestroyArray {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);

void BSBitField_BSBitFieldHeapAllocator_DestroyArray(Object* apThis)
{
	if (apThis->u10 > 1)
	{
	unsigned __int64 v0 = apThis->u0;
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)v0, false);
	apThis->u0 = 0;
	apThis->u8 = 0;
	}
}
}   // namespace ns_BSBitField_BSBitFieldHeapAllocator_DestroyArray

// @f4 0x1407cba20  bscore/bsbitfield.h:146
namespace ns_BSBitField_BSBitFieldHeapAllocator_InitArray {
uint64_t BSBitFieldHeapAllocator_Allocate(uint64_t, uint32_t);

void BSBitField_BSBitFieldHeapAllocator_InitArray(uint64_t self, uint64_t auiSize)
{
    *reinterpret_cast<uint32_t*>(self + 0x10) = ((static_cast<uint32_t>(auiSize) + 0x1f) >> 5);
    if (((static_cast<uint32_t>(auiSize) + 0x1f) >> 5) <= 1) {
        return;
    }
    BSBitFieldHeapAllocator_Allocate(self, ((static_cast<uint32_t>(auiSize) + 0x1f) >> 5));
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self);
    *reinterpret_cast<uint64_t*>(self + 0x8) = value3;
    return;
}
}   // namespace ns_BSBitField_BSBitFieldHeapAllocator_InitArray

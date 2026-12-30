// Functions of bsshader/BSShaderDismembermentData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xutility>
#include "MemoryManager.h"
#include <vector>
#include "BSTArray.h"
#include <new>
#include <xmmintrin.h>
#include <intrin.h>
#include "NiAVObject.h"

// @f4 0x14283a430  bsshader/BSShaderDismembermentData.cpp:29
namespace ns_BSDismember_BSShaderDismembermentExtraData_ctor_Blade {
struct BSShaderDismembermentExtraData;
struct Object2;

struct BSShaderDismembermentExtraData
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
    uint8_t pad19[0x17];
    unsigned char bSeveredLimb; // +0x30
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern unsigned char BSDismember_BSShaderDismembermentExtraData_vftable[];
extern unsigned char BSDismember_BSShaderDismembermentExtraData_sTag[];
void* BSTArrayBase_ctor(void*);
int BSTArrayBase_AddUninitialized(void*, void*, int, int);
void* BSTArrayHeapAllocator_ctor(void*);
void* NiExtraData_ctor(void*, void*);
void* NiExtraData_SetName(void*, void*);
void* BSTArray_ConstructItems_Blade(Object2*, int, int, void*);

void* BSDismember_BSShaderDismembermentExtraData_ctor_Blade(BSShaderDismembermentExtraData* apArg1, void* arHitData)
{
    StackObj20 tmp;
    NiExtraData_ctor(apArg1, arHitData);
    apArg1->m0 = BSDismember_BSShaderDismembermentExtraData_vftable;
    BSTArrayHeapAllocator_ctor(&apArg1->m18);
    Object2* sub = (Object2*)&apArg1->m18;
    BSTArrayBase_ctor(&sub->m10);
    apArg1->bSeveredLimb = 0;
    NiExtraData_SetName(apArg1, BSDismember_BSShaderDismembermentExtraData_sTag);
    int value6 = sub->m8;
    tmp.m8 = sub;
    tmp.m0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    int result5 = BSTArrayBase_AddUninitialized(&sub->m10, &tmp, value6, 0xe0);
    if (result5 != -1)
    {
        BSTArray_ConstructItems_Blade(sub, result5, 1, arHitData);
    }
    return apArg1;
}
}   // namespace ns_BSDismember_BSShaderDismembermentExtraData_ctor_Blade

// @f4 0x14283a4e0  bsshader/BSShaderDismembermentData.cpp:35
namespace ns_BSDismember_BSShaderDismembermentExtraData_dtor {
struct ShaderPartition;
struct ExtraData;

struct PartitionStorage
{
    ShaderPartition* entries;
    uint32_t capacity;
    uint32_t growth;
};

extern const void* const BSDismember_BSShaderDismembermentExtraData_vftable[];

void BSTArrayHeapAllocator_Deallocate(PartitionStorage* storage);
void BSTArrayBase_dtor(uint32_t* count);
void BSTArrayHeapAllocator_dtor(PartitionStorage* storage);
void NiExtraData_dtor(ExtraData* data);

struct PartitionArray
{
    PartitionStorage storage;
    uint32_t count;

    void Clear()
    {
        if (storage.entries)
        {
            BSTArrayHeapAllocator_Deallocate(&storage);
            count = 0;
        }
    }

    void Release()
    {
        Clear();
        BSTArrayBase_dtor(&count);
        BSTArrayHeapAllocator_dtor(&storage);
    }
};

struct ExtraData
{
    const void* dispatch;
    uint32_t referenceCount;
    const char* name;
};

struct BSShaderDismembermentExtraData : ExtraData
{
    PartitionArray partitions;

    void BSDismember_BSShaderDismembermentExtraData_dtor();
};

void BSShaderDismembermentExtraData::BSDismember_BSShaderDismembermentExtraData_dtor()
{
    dispatch = BSDismember_BSShaderDismembermentExtraData_vftable;
    partitions.Clear();
    partitions.Release();
    NiExtraData_dtor(this);
}
}   // namespace ns_BSDismember_BSShaderDismembermentExtraData_dtor

// @f4 0x14283a550  bsshader/BSShaderDismembermentData.cpp:40
namespace ns_BSDismember_BSShaderDismembermentExtraData_AddHitData {
// Vtable of BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>.  // src: PDB 1.10.155
extern "C" const unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

// BSDismember::Blade  // src: PDB 1.10.155
struct Blade;

// BSTArray<BSDismember::Blade,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct BladeArray
{
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// BSTArray<BSDismember::Blade,BSTArrayHeapAllocator>::ConstructItems<BSDismember::Blade const &>  // src: PDB 1.10.155
void BSTArray_ConstructItems_Blade(BladeArray* array, uint32_t index, uint32_t count, const Blade* items);

// BSDismember::BSShaderDismembermentExtraData  // src: PDB 1.10.155
struct BSShaderDismembermentExtraData
{
    char reserved[0x18];  // 0x00
    BladeArray kHitData;  // 0x18
    void AddHitData(const Blade* arHitData);
};

// BSDismember::BSShaderDismembermentExtraData::AddHitData  // src: PDB 1.10.155
void BSShaderDismembermentExtraData::AddHitData(const Blade* arHitData)
{
    BladeArray* pArray = &kHitData;
    uint32_t capacity = pArray->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&pArray->allocator);
    uint32_t index = pArray->base.AddUninitialized(functor, capacity, 0xE0u);
    if (index != 0xFFFFFFFFu)
        BSTArray_ConstructItems_Blade(pArray, index, 1u, arHitData);
}
}   // namespace ns_BSDismember_BSShaderDismembermentExtraData_AddHitData

// @f4 0x14283a5c0  bsshader/BSShaderDismembermentData.cpp:45
namespace ns_BSDismember_BSShaderDismembermentExtraData_ChangeHitBone {
class NiNode;
struct Entry {
    char pad00[0xc0];
    void* value;  // C0
    char padc8[0x18];
};
struct BSShaderDismembermentExtraData {
    char pad00[0x18];
    Entry* kHitData_pBuffer;  // 18
    void ChangeHitBone(uint32_t index, NiNode* value);
};

// Stores the value in entry index (0xe0 bytes each) at +0xc0.
void BSShaderDismembermentExtraData::ChangeHitBone(uint32_t auiIndex, NiNode* apBone)
{
    kHitData_pBuffer[auiIndex].value = apBone;
}
}   // namespace ns_BSDismember_BSShaderDismembermentExtraData_ChangeHitBone

// @f4 0x14283a5e0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BSShaderDismembermentData_lambda_add382bf_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x14283a5f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSShaderDismembermentData_lambda_add382bf_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool BSShaderDismembermentData_lambda_add382bf_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BSShaderDismembermentData_lambda_add382bf_operator_call

// @f4 0x14283a680  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSShaderDismembermentData_lambda_b4b30a1e_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSShaderDismembermentData_lambda_b4b30a1e_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_BSShaderDismembermentData_lambda_b4b30a1e_operator_call

// @f4 0x14283a6a0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSShaderDismembermentData_lambda_b4b30a1e_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, apArg);
	return true;
}

// @f4 0x14283a6d0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_Blade {
struct NiMatrix3 {
    __declspec(align(16)) float rows[3][4];
    NiMatrix3(const NiMatrix3& rhs) {
        _mm_store_ps(rows[0], _mm_load_ps(rhs.rows[0]));
        _mm_store_ps(rows[1], _mm_load_ps(rhs.rows[1]));
        _mm_store_ps(rows[2], _mm_load_ps(rhs.rows[2]));
    }
};
struct NiTransform {
    NiMatrix3 rotate;
    union {
        struct { float x, y, z, scale; };
        float translationAndScale[4];
    };
    NiTransform(const NiTransform& rhs) : rotate(rhs.rotate), scale(1.0f) {
        _mm_store_ps(translationAndScale, _mm_load_ps(rhs.translationAndScale));
    }
};
namespace BSDismember {
struct Blade {
    NiTransform localTransform, worldTransform;
    NiPoint3 origin, direction, normal, start, end;
    NiAVObject* object;
    NiPoint3 dimensions;
    bool active;
};
}

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0>
    void ConstructItems(unsigned, unsigned, P0);
};

template<> template<>
// src: PC_PDB_2019 0x14283a6d0
void BSTArray<BSDismember::Blade, BSTArrayHeapAllocator>::ConstructItems<const BSDismember::Blade&>(
    unsigned aiStartIndex, unsigned aiCount, const BSDismember::Blade& aP0)
{
    BSDismember::Blade* next = static_cast<BSDismember::Blade*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSDismember::Blade(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_Blade

// @f4 0x14283a830  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSDismember_Blade_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSDismember_Blade_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x14283a9a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSDismember_Blade_BSTArrayHeapAllocator_dtor {
struct BSDismember_Blade;  // BSDismember::Blade
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSDismember::Blade, BSTArrayHeapAllocator>
struct BSDismember_BladeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSDismember_Blade_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSDismember_BladeArray::BSTArray_BSDismember_Blade_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSDismember_Blade_BSTArrayHeapAllocator_dtor

// @f4 0x14283a9f0
namespace ns_BSDismember_BSShaderDismembermentExtraData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSDismember_BSShaderDismembermentExtraData_dtor(void*, int);

void* BSDismember_BSShaderDismembermentExtraData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSDismember_BSShaderDismembermentExtraData_dtor(apArg1, apArg2);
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
}   // namespace ns_BSDismember_BSShaderDismembermentExtraData_scalar_deleting_dtor

// @f4 0x14283aa50  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSDismember_Blade_BSTArrayHeapAllocator_Add {
extern void BSTArray_ConstructItems_Blade(uint8_t*, uint32_t, uint32_t, const void*);

// src: REASONED adds a slot, copies one entry into it on success, and returns the index.
uint32_t InsertHeapArrayValueOfSizeE0(uint8_t* fields, const void* aValue) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(callback, heap->capacity, 0xe0);
    if (index != UINT32_MAX) {
        BSTArray_ConstructItems_Blade(fields, index, 1, aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSDismember_Blade_BSTArrayHeapAllocator_Add

// @f4 0x14283aac0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSDismember_Blade_BSTArrayHeapAllocator_AddUninitialized {
struct BSDismember_Blade;  // BSDismember::Blade

// BSTArray<BSDismember::Blade, BSTArrayHeapAllocator>
struct BSDismember_BladeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSDismember_BladeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 224  /* sizeof(BSDismember::Blade) */);
}
}   // namespace ns_BSTArray_BSDismember_Blade_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x14283ab00  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSDismember_Blade_BSTArrayHeapAllocator_Clear {
struct BSDismember_Blade;  // BSDismember::Blade

// BSTArray<BSDismember::Blade, BSTArrayHeapAllocator>
struct BSDismember_BladeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSDismember_BladeArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSDismember_Blade_BSTArrayHeapAllocator_Clear

// @f4 0x14283ab40  bsshader/BSShaderDismembermentData.h:56
namespace ns_BSDismember_BSShaderDismembermentExtraData_GetRTTI {
class NiRTTI;
extern char BSDismember_BSShaderDismembermentExtraData_ms_RTTI;

class BGSProcedureRangeExecState
{
public:
    const void* BSDismember_BSShaderDismembermentExtraData_GetRTTI() const;
};

const void* BGSProcedureRangeExecState::BSDismember_BSShaderDismembermentExtraData_GetRTTI() const
{
    return &BSDismember_BSShaderDismembermentExtraData_ms_RTTI;
}
}   // namespace ns_BSDismember_BSShaderDismembermentExtraData_GetRTTI

// @f4 0x142b4bdc0  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderDismembermentData();

void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderDismembermentData()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderDismembermentData);
}

// @f4 0x142b4bdd0  bsshader/BSShaderDismembermentData.cpp:20
namespace ns_init_BSDismember_BSShaderDismembermentExtraData_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSDismember_BSShaderDismembermentExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSShaderDismembermentExtraData type by name.  src: STRING "BSShaderDismembermentExtraData"
void init_BSDismember_BSShaderDismembermentExtraData_ms_RTTI()
{
    NiRTTI_ctor(&BSDismember_BSShaderDismembermentExtraData_ms_RTTI, "BSShaderDismembermentExtraData", &NiExtraData_ms_RTTI);
}
}   // namespace ns_init_BSDismember_BSShaderDismembermentExtraData_ms_RTTI

// @f4 0x142b4bdf0  bsshader/BSShaderDismembermentData.cpp:21
namespace ns_init_BSDismember_BSShaderDismembermentExtraData_sTag {
class BSFixedString;

extern BSFixedString BSDismember_BSShaderDismembermentExtraData_sTag;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSDismember_BSShaderDismembermentExtraData_sTag();

// src: The initializer's string literal supplies the name.
void InitializeDISFixedString()
{
    BSFixedString_ctor_char(&BSDismember_BSShaderDismembermentExtraData_sTag, "DIS");
    atexit_atonexit(atexit_BSDismember_BSShaderDismembermentExtraData_sTag);
}
}   // namespace ns_init_BSDismember_BSShaderDismembermentExtraData_sTag

// @f4 0x142c09490
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderDismembermentData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderDismembermentData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderDismembermentData

// @f4 0x142c094a0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSDismember_BSShaderDismembermentExtraData_sTag;
void BSFixedString_dtor(void *object);

void atexit_BSDismember_BSShaderDismembermentExtraData_sTag() { BSFixedString_dtor(&BSDismember_BSShaderDismembermentExtraData_sTag); }

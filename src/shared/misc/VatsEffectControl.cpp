// Functions of shared/misc/VatsEffectControl in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiBound.h"
#include "NiTransform.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <string.h>
#include <new>
#include "BSScrapArray.h"
#include <atomic>
#include "MemoryManager.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "shared/OwnedRef.h"
#include "shared/PolymorphicObject.h"
#include "shared/RefCountedBlock.h"
#include "shared/SearchValue.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "shared/Geometry.h"
#include "shared/BSTArrayIterator.h"
#include "shared/FixedString.h"
#include "types/BSGeometrySegmentFlagData.h"
#include "types/BSGeometry.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiCollisionObject.h"
#include "types/NiNode.h"
#include "types/BSCullingProcess.h"
#include "types/NiCamera.h"
#include "types/BSGeometrySegmentData.h"
#include "types/ScrapHeap.h"
#include "types/VatsEffectControl.h"
#include "enums/BSContainer.h"
#include "enums/BSGraphics.h"
#include "enums/BSVisit.h"
#include "types/BSShaderManager.h"
#include "types/BSShaderProperty.h"

// @f4 0x1401e7d70  shared/misc/VatsEffectControl.cpp:233
namespace ns_VatsEffectTarget_ctor {
class BSFixedString {
public:
    BSFixedString(const BSFixedString&);
    const char* data;
};
extern BSFixedString BSGeometrySegmentFlagData_SegmentBoneDefaultC, BSGeometrySegmentFlagData_SegmentBoneDisabledC;
extern char BSTScatterTableKernel_deadbeef_uint_BSFixedString[];
void BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
struct SmallObjectArray {
    unsigned int capacity;
    union { NiAVObject* heap; NiAVObject* local[4]; } storage;
    BSTArrayBase base;
    SmallObjectArray() : capacity(0x80000000) { BSTArrayBase_ctor(&base); }
};
void BSTArray_Add_NiAVObject_32(SmallObjectArray*,NiAVObject*);
struct SegmentMap {
    char traits[12];
    unsigned int uiSize, uiFree, uiLastFree;
    const void* pTerminator;
    char allocator[8];
    void* pTable;
    SegmentMap() : uiSize(0),uiFree(0),uiLastFree(0),pTerminator(BSTScatterTableKernel_deadbeef_uint_BSFixedString),pTable(0) {}
};
class BSGeometrySegmentFlagData {
public:
    BSGeometrySegmentFlagData() : BaseBoneName(BSGeometrySegmentFlagData_SegmentBoneDisabledC) {}
    void SetAllSegmentBoneNames(const BSFixedString&);
    SegmentMap SegmentDeltas;
    BSFixedString BaseBoneName;
};
struct SegmentStateArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    SegmentStateArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
};
class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : refCount(0) {}
    unsigned int refCount;
};
class VatsEffectTarget : public BSIntrusiveRefCounted {
public:
    VatsEffectTarget(NiAVObject* apObject);
    SmallObjectArray Objects;
    BSGeometrySegmentFlagData Parts;
    SegmentStateArray SavedSegmentStates;
    void* OcclusionQueries[2];
    unsigned int QueryResults[2];
    bool bPartiallyLit;
};
// src: PC_PDB_2019 0x1401e7d70
VatsEffectTarget::VatsEffectTarget(NiAVObject* apObject) : bPartiallyLit(false) {
    if (apObject) BSTArray_Add_NiAVObject_32(&Objects,apObject);
    Parts.SetAllSegmentBoneNames(BSGeometrySegmentFlagData_SegmentBoneDefaultC);
    for (unsigned int i=0;i<2;++i) {
        OcclusionQueries[i]=0;
        QueryResults[i]=0xffffffff;
    }
}
}   // namespace ns_VatsEffectTarget_ctor

// @f4 0x1401e7e60  shared/misc/VatsEffectControl.cpp:245
namespace ns_VatsEffectTarget_dtor {
struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct SmallArray
{
    uint32_t capacity;
    uint32_t pad4;
    void* data;
    uint8_t pad10[0x18];
    uint32_t size;
    uint32_t pad2c;
};

struct VatsEffectTarget
{
    uint8_t pad0[0x8];
    SmallArray objects;
    uint8_t parts[0x8];
    uint8_t table[0x28];
    uint8_t fixedString[0x8];
    uint8_t savedStates[0x18];
    NiRefObject* queries[2];
    uint32_t results[2];
    uint8_t partiallyLit;
};

extern unsigned char BSGraphics_gRenderer[];
void BSFixedString_dtor(void*);
void BSTArrayBase_dtor(void*);
void BSTArray_dtor_GeometrySegmentState(void*);
void BSTScatterTableBase_dtor_uint_BSFixedString(void*);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void*);
void BSGraphics_Renderer_DestroyOcclusionQuery(void*, void*);

void VatsEffectTarget_dtor(VatsEffectTarget* apThis)
{
    NiRefObject** query = apThis->queries;
    __int64 index = 2;
    do
    {
        NiRefObject* q = *query;
        if (q != nullptr)
        {
            BSGraphics_Renderer_DestroyOcclusionQuery(BSGraphics_gRenderer, q);
            *query = nullptr;
        }
        ++query;
    } while (--index != 0);

    BSTArray_dtor_GeometrySegmentState(&apThis->savedStates[0]);
    BSFixedString_dtor(&apThis->fixedString[0]);
    BSTScatterTableBase_dtor_uint_BSFixedString(&apThis->table[0]);

    SmallArray* arr = &apThis->objects;
    uint32_t isLocal = arr->capacity >> 31;

    void** first = &arr->data;
    if (isLocal == 0)
        first = (void**)arr->data;
    if (first != nullptr)
    {
        uint32_t count = arr->size;
        void** p = &arr->data;
        if (isLocal == 0)
            p = (void**)arr->data;
        if (count != 0)
        {
            uint64_t n = count;
            do
            {
                NiRefObject* e = (NiRefObject*)*p;
                if (e != nullptr)
                {
                    long refs = _InterlockedDecrement(&e->m_uiRefCount);
                    if (refs == 0)
                        e->DeleteThis();
                }
                ++p;
            } while (--n != 0);
        }
        BSTSmallArrayHeapAllocatorCore_Deallocate(&arr->capacity);
        arr->size = 0;
    }
    BSTArrayBase_dtor(&arr->size);
}
}   // namespace ns_VatsEffectTarget_dtor

// @f4 0x1401e7f40  shared/misc/VatsEffectControl.cpp:259
namespace ns_VatsEffectTarget_AddTargetObject {
struct VatsEffectTarget;

struct VatsEffectTarget
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    void AddTargetObject();
};

void BSTArray_NiPointer_NiAVObject_BSTSmallArrayHeapAllocator_32_Add(void*);

void VatsEffectTarget::AddTargetObject()
{
    BSTArray_NiPointer_NiAVObject_BSTSmallArrayHeapAllocator_32_Add(&m8);
}
}   // namespace ns_VatsEffectTarget_AddTargetObject

// @f4 0x1401e7f50  shared/misc/VatsEffectControl.cpp:266
namespace ns_VatsEffectTarget_CreateOcclusionQueries {
struct SlotPool;
extern char BSGraphics_gRenderer;
void* BSGraphics_Renderer_CreateOcclusionQuery(void* table);

struct VatsEffectTarget {
    char pad[0x88];
    void* handles[2];
    int indices[2];
    void VatsEffectTarget_CreateOcclusionQueries();
};

void VatsEffectTarget::VatsEffectTarget_CreateOcclusionQueries()
{
    for (int i = 0; i < 2; i++) {
        handles[i] = BSGraphics_Renderer_CreateOcclusionQuery(&BSGraphics_gRenderer);
        indices[i] = -1;
    }
}
}   // namespace ns_VatsEffectTarget_CreateOcclusionQueries

// @f4 0x1401e7fb0  shared/misc/VatsEffectControl.cpp:278
namespace ns_VatsEffectTarget_RetrieveOcclusionResults {
extern uint8_t BSGraphics_gRenderer;

uint32_t BSGraphics_Renderer_GetOcclusionQueryResults(void* manager, void* object, int a3, int a4);
void BSGraphics_Renderer_DestroyOcclusionQuery(void* manager, void* object);

struct VatsEffectTarget
{
    uint8_t unk00[0x88];
    void* objects[2];
    uint32_t results[2];
    void RetrieveOcclusionResults();
};

void VatsEffectTarget::RetrieveOcclusionResults()
{
    void** objectSlot = objects;
    uint32_t* resultSlot = results;
    uint64_t remaining = 2;
    while (remaining != 0)
    {
        void* object = *objectSlot;
        if (object != 0)
        {
            *resultSlot = BSGraphics_Renderer_GetOcclusionQueryResults(&BSGraphics_gRenderer, object, 0, 0);
        }
        if (*resultSlot < 0xFFFFFFFF)
        {
            BSGraphics_Renderer_DestroyOcclusionQuery(&BSGraphics_gRenderer, *objectSlot);
            *objectSlot = 0;
        }
        ++resultSlot;
        ++objectSlot;
        --remaining;
    }
}
}   // namespace ns_VatsEffectTarget_RetrieveOcclusionResults

// @f4 0x1401e8120  shared/misc/VatsEffectControl.cpp:851

struct EntryObject
{
    long refCount;
};

struct RefCounted
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    long refCount;
};

extern "C" {
extern BSTArrayHeapAllocator VatsEffectControl_OcclusionQueryTargets;
extern uint32_t VatsEffectControl_OcclusionQueryTargets_iSize;
extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern RefCounted* spAccumulator;
extern RefCounted* spCustomCamera;
void VatsEffectTarget_dtor(EntryObject* object);
void MemoryManager_UpdateInitState(uint64_t* allocator, int* lockState);
void MemoryManager_Deallocate(uint64_t* allocator, EntryObject* object, int flags);
void BSTArrayHeapAllocator_Deallocate(void* allocator);
}

void VatsEffectControl::KillSDM()
{
    EntryObject** entries = (EntryObject**)VatsEffectControl_OcclusionQueryTargets.data;
    if (entries != nullptr)
    {
        uint32_t count = VatsEffectControl_OcclusionQueryTargets_iSize;
        if (count != 0)
        {
            EntryObject** entry = entries;
            uint64_t remaining = count;
            do
            {
                EntryObject* object = *entry;
                if (object != nullptr)
                {
                    long count0 = _InterlockedDecrement(&object->refCount);
                    if (count0 == 0)
                    {
                        VatsEffectTarget_dtor(object);
                        if (MemoryManager_Instance_uiinitFence != 2)
                        {
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        }
                        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
                    }
                }
                ++entry;
            } while (--remaining != 0);
        }
        BSTArrayHeapAllocator_Deallocate(&VatsEffectControl_OcclusionQueryTargets);
        VatsEffectControl_OcclusionQueryTargets_iSize = 0;
    }

    RefCounted* first = spAccumulator;
    if (first != nullptr)
    {
        spAccumulator = nullptr;
        if (_InterlockedDecrement(&first->refCount) == 0)
        {
            first->unk08();
        }
    }

    RefCounted* second = spCustomCamera;
    if (second != nullptr)
    {
        spCustomCamera = nullptr;
        if (_InterlockedDecrement(&second->refCount) == 0)
        {
            return second->unk08();
        }
    }
}


// @f4 0x1401e8220  shared/misc/VatsEffectControl.cpp:300

extern uint8_t VatsEffectControl_bEffectEnabled;
extern uint8_t VatsEffectControl_bDebugModeEnabled;
extern uint8_t VatsEffectControl_bDepthTestMask;
extern uint32_t VatsEffectControl_Targets_iSize;
extern void* ImageSpaceManager_pInstance;
extern float real_3f800000;

void ImageSpaceEffectVatsTarget_SetOverrideColor(float a, float b, float c);
void ImageSpaceEffectVatsTarget_ClearOverrideColor();

void VatsEffectControl::Enable(bool enable, bool mode)
{
    VatsEffectControl_bEffectEnabled = 1;
    VatsEffectControl_bDepthTestMask = mode;

    if (VatsEffectControl_Targets_iSize > 0) {
        void* p = ImageSpaceManager_pInstance;
        void* q = *(void**)((char*)p + 0x18);
        void* r = *(void**)((char*)q + 0x60);
        *(uint8_t*)((char*)r + 8) = 1;
    }

    if (enable != VatsEffectControl_bDebugModeEnabled) {
        if (enable) {
            float one = real_3f800000;
            ImageSpaceEffectVatsTarget_SetOverrideColor(one, one, one);
        } else {
            ImageSpaceEffectVatsTarget_ClearOverrideColor();
        }
        VatsEffectControl_bDebugModeEnabled = enable;
    }
}


// @f4 0x1401e82a0  shared/misc/VatsEffectControl.cpp:325
namespace ns_VatsEffectControl_Disable {
// src: PC_PDB_2019 0x1401e8650
class VatsEffectControl
{
public:
    static void ClearTargets();  // src: PC_PDB_2019 0x1401e8650
    static void Disable(bool abClearTargets);
};

struct Flag
{
    uint64_t unk00;
    uint8_t enabled;
};

struct Data
{
    char unk00[0x60];
    Flag* pFlag;

    Flag* GetFlag() const
    {
        return pFlag;
    }
};

struct Manager
{
    char unk00[0x18];
    Data* pData;
};

extern uint8_t VatsEffectControl_bEffectEnabled;
extern void* ImageSpaceManager_pInstance;

static Flag* LocalGetFlag()
{
    Manager* manager = (*reinterpret_cast<Manager**>(&ImageSpaceManager_pInstance));
    return manager ? manager->pData->GetFlag() : 0;
}

// src: PC_PDB_2019 0x1401e82a0
void VatsEffectControl::Disable(bool abClearTargets)
{
    if (abClearTargets) {
        ClearTargets();
    }
    VatsEffectControl_bEffectEnabled = 0;
    Flag* flag = LocalGetFlag();
    if (flag) {
        flag->enabled = 0;
    }
}
}   // namespace ns_VatsEffectControl_Disable

// @f4 0x1401e82e0  shared/misc/VatsEffectControl.cpp:517

extern const float fVatsEffectVerticalScanRate_uValue_str;
extern const float fVatsEffectVerticalScanDelayMin_uValue_str;
extern const float fVatsEffectVerticalScanDelayMax_uValue_str;
extern const float fVatsEffectPulseIntensity_uValue_str;
extern const float fVatsEffectPulseRate_uValue_str;
extern const float fVatsEffectFlickerBrightness_uValue_str;
extern const float fVatsEffectFlickerFrequency_uValue_str;
extern const float fVatsEffectFlickerDelayMax_uValue_str;
extern const float fVatsEffectFlickerDelayMin_uValue_str;
extern const float fVatsEffectFlickerDurationMax_uValue_str;
extern const float fVatsEffectFlickerDurationMin_uValue_str;

extern float VatsEffectControl_ScreenEffects;
extern float VatsEffectControl_ScreenEffects_fBurstAmount;
extern float VatsEffectControl_ScreenEffects_fBrightness;
extern float VatsEffectControl_ScreenEffects_fVScanState;
extern float VatsEffectControl_ScreenEffects_fVScanRate;
extern float VatsEffectControl_ScreenEffects_fPulseIntensity;
extern float VatsEffectControl_ScreenEffects_fPulseRate;
extern float VatsEffectControl_ScreenEffects_fFlickerMinDelay;
extern float VatsEffectControl_ScreenEffects_fFlickerMaxDelay;
extern float VatsEffectControl_ScreenEffects_fFlickerMinDuration;
extern float VatsEffectControl_ScreenEffects_fFlickerMaxDuration;
extern float VatsEffectControl_ScreenEffects_fFlickerFrequency;
extern float VatsEffectControl_ScreenEffects_fFlickerBrightness;
extern float VatsEffectControl_ScreenEffects_fVScanDelayMin;
extern float VatsEffectControl_ScreenEffects_fVScanDelayMax;

extern float ImageSpaceEffectVatsTarget_fVScanState;
extern float ImageSpaceEffectVatsTarget_fBrightness;
extern float ImageSpaceEffectVatsTarget_fBurstAmount;

void OldScreenEffectControl_Update(void* self);

void VatsEffectControl::Update()
{
    VatsEffectControl_ScreenEffects_fVScanRate = fVatsEffectVerticalScanRate_uValue_str;
    VatsEffectControl_ScreenEffects_fVScanDelayMin = fVatsEffectVerticalScanDelayMin_uValue_str;
    VatsEffectControl_ScreenEffects_fVScanDelayMax = fVatsEffectVerticalScanDelayMax_uValue_str;
    VatsEffectControl_ScreenEffects_fPulseIntensity = fVatsEffectPulseIntensity_uValue_str;
    VatsEffectControl_ScreenEffects_fPulseRate = fVatsEffectPulseRate_uValue_str;
    VatsEffectControl_ScreenEffects_fFlickerFrequency = fVatsEffectFlickerFrequency_uValue_str;
    VatsEffectControl_ScreenEffects_fFlickerBrightness = fVatsEffectFlickerBrightness_uValue_str;
    VatsEffectControl_ScreenEffects_fFlickerMinDelay = fVatsEffectFlickerDelayMin_uValue_str;
    VatsEffectControl_ScreenEffects_fFlickerMaxDelay = fVatsEffectFlickerDelayMax_uValue_str;
    VatsEffectControl_ScreenEffects_fFlickerMinDuration = fVatsEffectFlickerDurationMin_uValue_str;
    VatsEffectControl_ScreenEffects_fFlickerMaxDuration = fVatsEffectFlickerDurationMax_uValue_str;
    OldScreenEffectControl_Update(&VatsEffectControl_ScreenEffects);
    ImageSpaceEffectVatsTarget_fBrightness = VatsEffectControl_ScreenEffects_fBrightness;
    ImageSpaceEffectVatsTarget_fBurstAmount = VatsEffectControl_ScreenEffects_fBurstAmount;
    ImageSpaceEffectVatsTarget_fVScanState = VatsEffectControl_ScreenEffects_fVScanState;
}


// @f4 0x1401e83e0  shared/misc/VatsEffectControl.cpp:339
namespace ns_VatsEffectControl_AddTarget {
struct Target {
    long refCount;
    char pad[0x2c];
    int count;
};
struct PtrArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
struct Inner { char pad[8]; char dirty; };
struct Mid { char pad[0x60]; Inner* inner; };
struct Mgr { char pad[0x18]; Mid* mid; };

extern BSSpinLock TargetArrayLock;
extern PtrArray VatsEffectControl_Targets;
extern char VatsEffectControl_bEffectEnabled;
extern Mgr* ImageSpaceManager_pInstance;
extern float fVatsEffectBurstIntensity_uValue_str;
extern float fVatsEffectBurstFadeRate_uValue_str;
extern float VatsEffectControl_ScreenEffects_fBurstState;
extern float VatsEffectControl_ScreenEffects_fBurstFadeRate;

void VatsEffectControl_AddTarget(Target** aspTarget) {
    TargetArrayLock.Lock();
    if (*aspTarget && (*aspTarget)->count) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&VatsEffectControl_Targets.allocator);
        uint32_t idx = VatsEffectControl_Targets.base.AddUninitialized(functor, VatsEffectControl_Targets.allocator.capacity, 8);
        if (idx != 0xFFFFFFFF) {
            Target** slot = (Target**)VatsEffectControl_Targets.allocator.data + idx;
            if (slot) {
                *slot = *aspTarget;
                if (*aspTarget)
                    _InterlockedIncrement(&(*aspTarget)->refCount);
            }
        }
        if (VatsEffectControl_bEffectEnabled)
            ImageSpaceManager_pInstance->mid->inner->dirty = 1;
        VatsEffectControl_ScreenEffects_fBurstState = fVatsEffectBurstIntensity_uValue_str;
        VatsEffectControl_ScreenEffects_fBurstFadeRate = fVatsEffectBurstFadeRate_uValue_str;
    }
    TargetArrayLock.Unlock();
}
}   // namespace ns_VatsEffectControl_AddTarget

// @f4 0x1401e85a0  shared/misc/VatsEffectControl.cpp:370
namespace ns_VatsEffectControl_RemoveTarget {
struct SmartPointer {
    void* ptr;
};

extern BSSpinLock TargetArrayLock;
extern SmartPointer* VatsEffectControl_Targets;
extern uint32_t VatsEffectControl_Targets_iSize;

void BSTArray_Remove_VatsEffectTarget(void* array, uint32_t index, uint32_t count);

void VatsEffectControl_RemoveTarget(SmartPointer* arspTarget)
{
    TargetArrayLock.Lock(0);

    uint32_t size = VatsEffectControl_Targets_iSize;
    uint32_t found = UINT32_MAX;
    for (uint32_t i = 0; i < size && found == UINT32_MAX; ++i)
    {
        if (VatsEffectControl_Targets[i].ptr == arspTarget->ptr)
            found = i;
    }

    if (found != UINT32_MAX)
        BSTArray_Remove_VatsEffectTarget(&VatsEffectControl_Targets, found, 1);

    TargetArrayLock.Unlock();
}
}   // namespace ns_VatsEffectControl_RemoveTarget

// @f4 0x1401e8650  shared/misc/VatsEffectControl.cpp:377
namespace ns_VatsEffectControl_ClearTargets {
struct NiRefObject {
    virtual void Unk_00();
    virtual void DeleteThis();
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char MemoryManager_Instance_uiinitFence[];
extern unsigned char VatsEffectControl_Targets[];
extern unsigned char VatsEffectControl_Targets_iSize[];
extern unsigned char VatsEffectControl_EffectOccluders[];
extern unsigned char VatsEffectControl_EffectOccluders_iSize[];
extern unsigned char TargetArrayLock[];
extern unsigned char TargetArrayLock_uiLockCount[];
void BSSpinLock_Lock(__int64, int);
void VatsEffectTarget_dtor(__int64);
void MemoryManager_Deallocate(__int64, __int64, int);
void MemoryManager_UpdateInitState(__int64, __int64);
void BSTArrayHeapAllocator_Deallocate(__int64);

void VatsEffectControl_ClearTargets(void)
{
    unsigned int value;
    __int64 count;
    __int64 ptr;
    unsigned int value2;
    __int64 count2;
    __int64 ptr2;
    int interlockedDecrement;
    BSSpinLock_Lock((__int64)TargetArrayLock, 0);
    __int64 cursor = *(__int64*)VatsEffectControl_Targets;
    if (cursor != 0) {
        value = *(int*)VatsEffectControl_Targets_iSize;
        if (value != 0) {
            count = value;
            do {
                ptr = *(__int64*)cursor;
                if (ptr != 0) {
                    interlockedDecrement = _InterlockedDecrement((long*)ptr);
                    if (interlockedDecrement == 0) {
                        VatsEffectTarget_dtor(ptr);
                        if (*(int*)MemoryManager_Instance_uiinitFence != 2) {
                            MemoryManager_UpdateInitState((__int64)MemoryManager_Instance_cbuffer, (__int64)MemoryManager_Instance_uiinitFence);
                        }
                        MemoryManager_Deallocate((__int64)MemoryManager_Instance_cbuffer, ptr, 0);
                    }
                }
                cursor = cursor + 8;
                count = count - 1;
            } while (count != 0);
        }
        BSTArrayHeapAllocator_Deallocate((__int64)VatsEffectControl_Targets);
        *(int*)VatsEffectControl_Targets_iSize = 0;
    }
    __int64 cursor2 = *(__int64*)VatsEffectControl_EffectOccluders;
    if (cursor2 != 0) {
        value2 = *(int*)VatsEffectControl_EffectOccluders_iSize;
        if (value2 != 0) {
            count2 = value2;
            do {
                ptr2 = *(__int64*)cursor2;
                if (ptr2 != 0) {
                    if (_InterlockedDecrement((long*)(ptr2 + 8)) == 0) {
                        ((NiRefObject*)ptr2)->DeleteThis();
                    }
                }
                cursor2 = cursor2 + 8;
                count2 = count2 - 1;
            } while (count2 != 0);
        }
        BSTArrayHeapAllocator_Deallocate((__int64)VatsEffectControl_EffectOccluders);
        *(int*)VatsEffectControl_EffectOccluders_iSize = 0;
    }
    unsigned int value3 = *(int*)TargetArrayLock_uiLockCount;
    if (value3 + -1 == 0) {
        *(int*)TargetArrayLock = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)(__int64)TargetArrayLock_uiLockCount, (long)0, (long)(int)value3);
        return;
    }
    _InterlockedDecrement((long*)(__int64)TargetArrayLock_uiLockCount);
}
}   // namespace ns_VatsEffectControl_ClearTargets

// @f4 0x1401e8780  shared/misc/VatsEffectControl.cpp:493
namespace ns_VatsEffectControl_FindAvailableParts {
uint64_t BSVisit_TraverseScenegraphGeometries_lambda_ae99e279(uint64_t, uint64_t);

uint64_t VatsEffectControl_FindAvailableParts(uint64_t auiParts_out, uint64_t apObject)
{
    uint64_t outputValue1;
    outputValue1 = auiParts_out;
    const uint64_t callResult1 = BSVisit_TraverseScenegraphGeometries_lambda_ae99e279(apObject, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult1;
}
}   // namespace ns_VatsEffectControl_FindAvailableParts

// @f4 0x1401e87b0  shared/misc/VatsEffectControl.cpp:828
namespace ns_VatsEffectControl_SetCustomCamera {
struct NiCamera
{
    virtual void Unk00();
    virtual void Release();

    long m_uiRefCount;
};

extern NiCamera* spCustomCamera;

void VatsEffectControl_SetCustomCamera(NiCamera* apCamera)
{
    NiCamera* previous = spCustomCamera;
    if (previous == apCamera)
        return;

    if (apCamera != 0)
        _InterlockedIncrement(&apCamera->m_uiRefCount);

    spCustomCamera = apCamera;

    if (previous != 0 && _InterlockedDecrement(&previous->m_uiRefCount) == 0)
        previous->Release();
}
}   // namespace ns_VatsEffectControl_SetCustomCamera

// @f4 0x1401e95f0  shared/misc/VatsEffectControl.cpp:537
namespace ns_VatsEffectControl_RenderDebugMask {
class NiCamera;
extern unsigned char BSGraphics_gRenderTargetManager[];
extern unsigned char BSGeometrySegmentFlagData_SegmentBoneDisabledC[];
extern unsigned char BSGraphics_gRenderer[];
extern void* BSShaderManager_St;

struct VatsEffectTarget;
struct NiNodeLite;
struct BSGeometry;

struct AccumulatorData
{
    char pad[0x558];
    void* pActiveShadowSceneNode;
    int eRenderMode;
};
extern AccumulatorData* spAccumulator;
extern VatsEffectTarget** VatsEffectControl_Targets;
extern unsigned VatsEffectControl_Targets_iSize;

struct BSCullingProcess
{
    char pad[0x198];
};

struct BSGeometrySegmentData
{
    char pad[0x2c];
    int segmentCount;
    char pad2[0xd];
    unsigned char flag;
};

struct NiNodeLite
{
    char pad[0x128];
    void** children;
    unsigned short pad2;
    unsigned short childCount;
};

struct NiObject
{
    virtual void dtr() {}
    virtual void DeleteThis() {}
    virtual void* GetRTTI() { return nullptr; }
    virtual void* IsNode() { return nullptr; }
    virtual NiNodeLite* IsNode_2() { return nullptr; }
    virtual void* IsSwitchNode() { return nullptr; }
    virtual void* IsFadeNode() { return nullptr; }
    virtual void* IsMultiBoundNode() { return nullptr; }
    virtual BSGeometry* IsGeometry() { return nullptr; }
};

struct BSGeometry
{
    virtual void v0() {}
    virtual void DeleteThis() {}
    virtual void GetRTTI() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual void IsSwitchNode() {}
    virtual void IsFadeNode() {}
    virtual void IsMultiBoundNode() {}
    virtual void IsGeometry() {}
    virtual void IsTriStrips() {}
    virtual void IsTriShape() {}
    virtual void IsDynamicTriShape() {}
    virtual void IsSegmentedTriShape() {}
    virtual void IsSubIndexTriShape() {}
    virtual void IsNiGeometry() {}
    virtual void IsNiTriBasedGeom() {}
    virtual void IsNiTriShape() {}
    virtual void IsParticlesGeom() {}
    virtual void IsParticleSystem() {}
    virtual void IsLinesGeom() {}
    virtual void IsLight() {}
    virtual void IsBhkNiCollisionObject() {}
    virtual void IsBhkBlendCollisionObject() {}
    virtual void IsBhkRigidBody() {}
    virtual void IsBhkLimitedHingeConstraint() {}
    virtual void IsbhkNPCollisionObject() {}
    virtual void CreateClone() {}
    virtual void LoadBinary() {}
    virtual void LinkObject() {}
    virtual void RegisterStreamables() {}
    virtual void SaveBinary() {}
    virtual void IsEqual() {}
    virtual void ProcessClone() {}
    virtual void PostLinkObject() {}
    virtual void StreamCanSkip() {}
    virtual void GetStreamableRTTI() {}
    virtual void GetBlockAllocationSize() {}
    virtual void GetGroup() {}
    virtual void SetGroup() {}
    virtual void IsNiControllerManager() {}
    virtual void UpdateControllers() {}
    virtual void PerformOp() {}
    virtual void AttachProperty() {}
    virtual void SetMaterialNeedsUpdate() {}
    virtual void SetDefaultMaterialNeedsUpdateFlag() {}
    virtual void SetAppCulled() {}
    virtual void GetObjectByName() {}
    virtual void SetSelectiveUpdateFlags() {}
    virtual void UpdateDownwardPass() {}
    virtual void UpdateSelectedDownwardPass() {}
    virtual void UpdateRigidDownwardPass() {}
    virtual void UpdateWorldBound() {}
    virtual void UpdateWorldData() {}
    virtual void UpdateTransformAndBounds() {}
    virtual void UpdateTransforms() {}
    virtual void PreAttachUpdate() {}
    virtual void PostAttachUpdate() {}
    virtual void OnVisible() {}
    virtual void UpdatePropertyControllers() {}
    virtual BSGeometrySegmentData* GetSegmentData() { return nullptr; }
};

struct VatsEffectTarget
{
    unsigned int refCount;
    unsigned int pad0;
    unsigned int allocFlags;
    unsigned int pad1;
    void* objectsData;
    char inlineRest[0x18];
    unsigned int segmentCount;
    unsigned int pad2;
    char parts[8];
};

struct MaxSegmentVisitor
{
    unsigned int* uimaxSegmentCount;
};

struct RenderHighlightedPart
{
    VatsEffectTarget* rtarget;
    void** apCamera;
    BSCullingProcess* culler;
};

void BSCullingProcess_ctor(__int64, int);
void BSCullingProcess_dtor(__int64);
void BSCullingProcess_SetAccumulator(__int64, __int64);
void BSGraphics_Renderer_Flush(__int64);
void BSGraphics_Renderer_SetClearColor(__int64, float, float, float, float);
void BSGraphics_RenderTargetManager_SetCurrentRenderTarget(__int64, int, int, int);
void BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(__int64, int, int, int, bool);
void BSGraphics_RenderTargetManager_SetCurrentViewportDefault(__int64);
void BSGraphics_RenderTargetManager_AcquireDepthStencil(__int64, int);
void BSGraphics_RenderTargetManager_ReleaseDepthStencil(__int64, int);
void BSShaderManager_SetRenderMode(int);
int GetMaxSubSegmentCount_VatsEffectTarget(__int64, int);
void VatsEffectControl_lambda_f4b82b16_operator_call(__int64, int, int);
int BSVisit_TraverseScenegraphGeometries_lambda_a800e53e(void*, MaxSegmentVisitor*);
char operator_ne_BSFixedString_char(__int64, __int64);
__int64 BSGeometrySegmentFlagData_GetSegmentBoneName(__int64, int);

void VatsEffectControl_RenderDebugMask(void* apCamera)  // VatsEffectControl::RenderDebugMask  // src: PDB 1.10.155
{
    unsigned int i;
    unsigned int maxSegments;
    BSGraphics_Renderer_SetClearColor((__int64)BSGraphics_gRenderer, 0.0f, 0.0f, 0.0f, 0.0f);
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget((__int64)BSGraphics_gRenderTargetManager, 0, 15, BSGraphics::SRTM_CLEAR);
    BSGraphics_RenderTargetManager_AcquireDepthStencil((__int64)BSGraphics_gRenderTargetManager, 4);
    BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget((__int64)BSGraphics_gRenderTargetManager, 4, BSGraphics::SRTM_CLEAR, 0, false);
    BSGraphics_RenderTargetManager_SetCurrentViewportDefault((__int64)BSGraphics_gRenderTargetManager);
    BSGraphics_Renderer_Flush((__int64)BSGraphics_gRenderer);

    BSCullingProcess culler;
    RenderHighlightedPart lambda;
    MaxSegmentVisitor visitor;
    BSCullingProcess_ctor((__int64)&culler, 0);
    BSCullingProcess_SetAccumulator((__int64)&culler, (__int64)spAccumulator);
    spAccumulator->pActiveShadowSceneNode = BSShaderManager_St;
    BSShaderManager_SetRenderMode(0x22);
    i = 0;
    spAccumulator->eRenderMode = BSShaderManager::BSSM_RENDER_VATS_MASK_DEBUG;

    for (i = 0; i < VatsEffectControl_Targets_iSize; ++i)
    {
        maxSegments = 0;
        unsigned int segIndex = 0;
        VatsEffectTarget* target = VatsEffectControl_Targets[i];
        if (target->segmentCount > 0u)
        {
            do
            {
                void** objects = &target->objectsData;
                if ((target->allocFlags & 0x80000000u) == 0)
                    objects = *(void***)objects;
                NiObject* segmentObj = (NiObject*)objects[segIndex];

                unsigned int geoMax = 0;
                if (segmentObj)
                {
                    unsigned int visitControl = 0;
                    visitor.uimaxSegmentCount = &geoMax;
                    BSGeometry* geometry = segmentObj->IsGeometry();
                    if (geometry)
                    {
                        BSGeometrySegmentData* segData = geometry->GetSegmentData();
                        if (segData)
                        {
                            unsigned int candidate = 1;
                            if (segData->flag == 0)
                                candidate = segData->segmentCount;
                            if (*visitor.uimaxSegmentCount > candidate)
                                candidate = *visitor.uimaxSegmentCount;
                            *visitor.uimaxSegmentCount = candidate;
                        }
                    }
                    else
                    {
                        NiNodeLite* node = segmentObj->IsNode_2();
                        if (node)
                        {
                            unsigned int childCount = node->childCount;
                            unsigned int childIndex = 0;
                            if (childCount != 0)
                            {
                                unsigned __int64 byteOffset = 0;
                                do
                                {
                                    if (visitControl == 1)
                                        break;
                                    unsigned __int64 childrenAddr = (unsigned __int64)node->children;
                                    unsigned __int64 childAddr = childrenAddr + byteOffset;
                                    void* child = *(void**)childAddr;
                                    visitControl = BSVisit_TraverseScenegraphGeometries_lambda_a800e53e(child, &visitor);
                                    ++childIndex;
                                    byteOffset += 8;
                                } while (childIndex < childCount);
                            }
                        }
                    }
                }
                unsigned int tempMax = geoMax;
                if (maxSegments > tempMax)
                    tempMax = maxSegments;
                ++segIndex;
                maxSegments = tempMax;
            } while (segIndex < target->segmentCount);
        }

        for (unsigned int j = 0; j < maxSegments; ++j)
        {
            __int64 boneName = BSGeometrySegmentFlagData_GetSegmentBoneName((__int64)&target->parts, ((unsigned char)j << 16) | 0xff00);
            if (operator_ne_BSFixedString_char((__int64)BSGeometrySegmentFlagData_SegmentBoneDisabledC, boneName))
            {
                lambda.rtarget = target;
                lambda.apCamera = &apCamera;
                lambda.culler = &culler;
                VatsEffectControl_lambda_f4b82b16_operator_call((__int64)&lambda, j, 0xff);
                unsigned int maxSub = GetMaxSubSegmentCount_VatsEffectTarget((__int64)target, j);
                unsigned int k = 0;
                if (maxSub != 0)
                {
                    do
                    {
                        VatsEffectControl_lambda_f4b82b16_operator_call((__int64)&lambda, j, k);
                        ++k;
                    } while (k < maxSub);
                }
            }
        }
    }

    BSCullingProcess_SetAccumulator((__int64)&culler, 0);
    BSGraphics_RenderTargetManager_ReleaseDepthStencil((__int64)BSGraphics_gRenderTargetManager, 4);
    BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget((__int64)BSGraphics_gRenderTargetManager, 1, BSGraphics::SRTM_NO_CLEAR, 0, false);
    BSShaderManager_SetRenderMode(0);
    BSCullingProcess_dtor((__int64)&culler);
}
}   // namespace ns_VatsEffectControl_RenderDebugMask

// @f4 0x1401e9970  shared/misc/VatsEffectControl.cpp:388
namespace ns_VatsEffectControl_SetupVatsFlags {
// src: PC_PDB_2019 0x1401e9970

class NiAVObject;

namespace BSGraphics {
class OcclusionQuery;
}

// The engine's small array: the elements sit in the object itself until the array
// outgrows them, then a heap block is used and its pointer takes their place.
template <class T, uint32_t N>
class BSTSmallArray {
public:
    T* GetData() { return (uiFlags & 0x80000000u) ? aData : pData; }

    T& operator[](uint32_t auiIndex) { return GetData()[auiIndex]; }

    uint32_t GetSize() const { return uiSize; }

private:
    uint32_t uiFlags;       // +0x00  0x80000000: the elements are stored inline
    uint32_t uiCapacity;    // +0x04
    union {
        T aData[N];         // +0x08
        T* pData;
    };
    uint32_t uiSize;        // +0x28
};


// The segment state saved before the effect replaced it.
class VatsSegmentStateArray {
public:
    void* pData;            // +0x00
    uint32_t uiCapacity;    // +0x08
    uint32_t uiUnknown0C;   // +0x0C
    uint32_t uiSize;        // +0x10
};

// One actor or object the VATS effect is applied to.
class VatsEffectTarget {
public:
    uint32_t uiRefCount;                                  // +0x00
    uint32_t uiUnknown04;                                 // +0x04
    BSTSmallArray<NiAVObject*, 4> Objects;                // +0x08
    BSGeometrySegmentFlagData Parts;                      // +0x38
    VatsSegmentStateArray SavedSegmentStates;             // +0x70
    BSGraphics::OcclusionQuery* OcclusionQueries[2];      // +0x88
    uint32_t QueryResults[2];                             // +0x98
    bool bPartiallyLit;                                   // +0xA0
};

unsigned int VatsEffectControl_EnableVatsSegments(VatsEffectTarget& arTarget, NiAVObject& arObject);
unsigned int VatsEffectControl_RestoreOriginalSegments(VatsEffectTarget& arTarget);
bool BSShaderProperty_SetFlagRecurse(NiAVObject* apObject, uint32_t aeFlag, bool abValue, bool abRecurse, uint32_t aeMask);
void BSShaderUtil_ClearRenderPasses(NiAVObject* apObject);

class VatsEffectControl {
private:
    static unsigned int SetupVatsFlags(VatsEffectTarget& arTarget, bool bVatsEnabled);
};

// Flags the segments of every object of the target for the VATS shader and returns
// the number of segments set up.
unsigned int VatsEffectControl::SetupVatsFlags(VatsEffectTarget& arTarget, bool bVatsEnabled)
{
    unsigned int uiSegments = 0;

    for (uint32_t uiIndex = 0; uiIndex < arTarget.Objects.GetSize(); ++uiIndex) {
        NiAVObject*& spObject = arTarget.Objects[uiIndex];
        if (!spObject)
            continue;

        BSShaderProperty_SetFlagRecurse(spObject, BSShaderProperty::BSSP_FLAG_VATS_TARGET, bVatsEnabled, false, BSShaderProperty::BSSP_FLAG_COUNT);

        BSShaderProperty_SetFlagRecurse(spObject, BSShaderProperty::BSSP_FLAG_VATS_TARGET_DRAW_ALL, bVatsEnabled && !arTarget.bPartiallyLit, false, BSShaderProperty::BSSP_FLAG_COUNT);

        BSShaderUtil_ClearRenderPasses(spObject);

        if (bVatsEnabled)
            uiSegments += VatsEffectControl_EnableVatsSegments(arTarget, *spObject);
        else
            uiSegments += VatsEffectControl_RestoreOriginalSegments(arTarget);
    }

    return uiSegments;
}
}   // namespace ns_VatsEffectControl_SetupVatsFlags

// @f4 0x1401e9c00  shared/misc/VatsEffectControl.cpp:477
namespace ns_VatsEffectControl_RestoreOriginalSegments {
struct Item
{
    char pad00[0x28];
    uint32_t count;             // 0x28
    uint32_t amount;            // 0x2c
    uint32_t pad30;
    uint32_t limit;             // 0x34
    char pad38[5];
    bool flag3d;                // 0x3d
};

struct Entry
{
    Item* item;       // 0x00
    char extra[0x38];           // 0x08
};

void BSGeometrySegmentFlagData_ApplyTo(void* extra, Item* item);

struct VatsEffectTarget
{
    char pad00[0x70];
    Entry* SavedSegmentStates_pBuffer;   // 0x70
    char pad78[8];
    uint32_t SavedSegmentStates_iSize;              // 0x80
    char pad84[0x20 - 4];
    bool bPartiallyLit;                // 0xa0

    inline Entry* begin() { return SavedSegmentStates_iSize == 0 ? 0 : SavedSegmentStates_pBuffer; }
    inline Entry* end() { return SavedSegmentStates_iSize == 0 ? 0 : SavedSegmentStates_pBuffer + SavedSegmentStates_iSize; }
    uint32_t VatsEffectControl_RestoreOriginalSegments();
};

uint32_t VatsEffectTarget::VatsEffectControl_RestoreOriginalSegments()
{
    uint32_t total = 0;
    Entry* it = begin();
    Entry* last = end();
    for (; it != last; ++it)
    {
        if (bPartiallyLit)
            BSGeometrySegmentFlagData_ApplyTo(it->extra, it->item);
        Item* item = it->item;
        uint32_t n;
        if (item->flag3d && item->limit > 0)
            n = 1;
        else
            n = item->count;
        total += n;
    }
    return total;
}
}   // namespace ns_VatsEffectControl_RestoreOriginalSegments

// @f4 0x1401e9ca0  shared/misc/VatsEffectControl.cpp:69
namespace ns_RegisterRecurse {
namespace BSStringPool {
    class Entry;
}

class BSFixedString {
public:
    unsigned int QLength() const;
    const char* QString() const;
    bool operator==(const BSFixedString& arRhs) const { return pData == arRhs.pData; }

    BSStringPool::Entry* pData;
};

struct NiRTTI;
class NiAVObject;
class NiNode;
class NiSwitchNode;


class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNiNode();
    virtual NiNode* IsNode();
    virtual NiSwitchNode* IsSwitchNode();
    virtual void UnkSlot06();
    virtual void UnkSlot07();
    virtual BSGeometry* IsGeometry();
};

class NiTimeController;
class NiObjectNET : public NiObject {
public:
    BSFixedString m_name;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* m_spExtra;
};

class NiAVObject : public NiObjectNET {
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiCollisionObject* m_spCollisionObject;
    unsigned long long m_uFlags;
    unsigned long long uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

template <class T>
class NiTArray {
public:
    virtual ~NiTArray();
    T* m_pBase;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usTSize;
    unsigned short m_usGrowBy;
};

class NiNode : public NiAVObject {
public:
    NiTArray<NiAVObject*> m_kChildren;
};

class NiSwitchNode : public NiNode {
public:
    NiAVObject* GetActiveChild() const;
};

class BSShaderAccumulator {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void StartAccumulating();
    virtual void FinishAccumulating();
    virtual void RegisterObjectArray();
    virtual void StartGroupingAlphas();
    virtual void StopGroupingAlphas();
    virtual void RegisterObject(BSGeometry* apGeom);
};

extern const char* AllowWorkshopEffectShaderPrefix;
extern const NiRTTI BGSDecalNode_ms_RTTI;
extern BSFixedString strLimbNodeName;
extern BSShaderAccumulator* spAccumulator;
extern bool BSShaderManager_St_bEffectShaderVATSHighlight;

namespace {
// src: PC_PDB_2019 0x1401e9ca0
void RegisterRecurse(NiAVObject* apObj, bool aAllowEffectShaderHighlight) {
    bool bAllow = aAllowEffectShaderHighlight;
    if (!bAllow && apObj->m_name.QLength() >= 4) {
        const char* pPrefix = AllowWorkshopEffectShaderPrefix;
        if (strncmp(apObj->m_name.QString(), pPrefix, 4) == 0) {
            bAllow = true;
        }
    }

    NiNode* pNode = apObj->IsNode();
    BSGeometry* pGeom = apObj->IsGeometry();
    NiSwitchNode* pSwitch = apObj->IsSwitchNode();

    if (apObj->m_uFlags & 1) {
        return;
    }

    if (pSwitch) {
        RegisterRecurse(pSwitch->GetActiveChild(), bAllow);
        return;
    }

    if (pNode && pNode->GetRTTI() != &BGSDecalNode_ms_RTTI && !(pNode->m_name == strLimbNodeName)) {
        for (unsigned int i = 0; i < pNode->m_kChildren.m_usESize; ++i) {
            NiAVObject* pChild = pNode->m_kChildren.m_pBase[i];
            if (pChild) {
                RegisterRecurse(pChild, bAllow);
            }
        }
        return;
    }

    if (pGeom) {
        bool bPrev = BSShaderManager_St_bEffectShaderVATSHighlight;
        BSShaderManager_St_bEffectShaderVATSHighlight = bAllow;
        spAccumulator->RegisterObject(pGeom);
        BSShaderManager_St_bEffectShaderVATSHighlight = bPrev;
    }
}
}
}   // namespace ns_RegisterRecurse

// @f4 0x1401e9df0  shared/misc/VatsEffectControl.cpp:109
namespace ns_AccumulateSceneWithoutSkinnedDecals {
struct ObjectType;
struct SceneNode;
struct SceneOperation;
struct SceneOperationContext;

struct NiAVObject {
    virtual void DeleteThis();
    virtual void Dispose();
    virtual const ObjectType* GetType() const;
    virtual void* AsObject();
    virtual SceneNode* AsNode();
};

struct SceneNode : NiAVObject {
    unsigned char nodeState[0x120];
    NiAVObject** children;
    uint16_t childCapacity;
    uint16_t childSlots;
};

extern const ObjectType BGSDecalNode_ms_RTTI;
void BSShaderUtil_AccumulateScene(SceneOperation* operation, NiAVObject* object,
    SceneOperationContext* context, bool includeChildren);

void AccumulateSceneWithoutSkinnedDecals(SceneOperation* apCamera, NiAVObject* pCurrentTarget, SceneOperationContext* arCuller)
{
    if (!pCurrentTarget)
        return;

    SceneNode* node = pCurrentTarget->AsNode();
    if (node)
    {
        const uint32_t childSlots = node->childSlots;
        if (childSlots)
        {
            size_t index = 0;
            size_t remaining = childSlots;
            do
            {
                pCurrentTarget = *reinterpret_cast<NiAVObject**>(reinterpret_cast<unsigned char*>(node->children) + index);
                if (!pCurrentTarget || pCurrentTarget->GetType() != &BGSDecalNode_ms_RTTI)
                    BSShaderUtil_AccumulateScene(apCamera, pCurrentTarget, arCuller, false);
                index += sizeof(NiAVObject*);
            } while (--remaining);
        }
    }
    else
    {
        BSShaderUtil_AccumulateScene(apCamera, pCurrentTarget, arCuller, false);
    }
}
}   // namespace ns_AccumulateSceneWithoutSkinnedDecals

// @f4 0x1401e9ed0  shared/misc/VatsEffectControl.cpp:134
namespace ns_AccumulateVatsTarget {
// src: PC_PDB_2019 0x1401e9ed0 (`anonymous namespace'::AccumulateVatsTarget, Shared/misc/VatsEffectControl.cpp)


class NiAVObject
{
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
    virtual void IsSwitchNode();
    virtual NiNode* IsNode();

    bool GetAppCulled() const { return (uiFlags >> 14) & 1; }

    char unk008[0x108 - 0x8];
    unsigned __int64 uiFlags;  // 108
};


// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    unsigned int uiCapacity : 31;  // 00
    unsigned int bLocal : 1;
    union
    {
        void* pHeap;
        char Local[N];
    };  // 08
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>
{
public:
    T& operator[](unsigned int auiIndex) { return ((T*)this->GetBuffer())[auiIndex]; }

    unsigned int uiSize;  // 28
};

class VatsEffectTarget
{
public:
    unsigned int uiRefCount;                         // 00
    BSTSmallArray<NiPointer<NiAVObject>, 4> Objects;  // 08
};

// Reasoned names: the object behind spAccumulator brackets a camera pass (slots 40/41).
class BSShaderAccumulator
{
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void BeginCamera(NiCamera* apCamera);
    virtual void EndCamera();
};

extern int BSShaderManager_usRenderMode;
extern BSShaderAccumulator* spAccumulator;
extern bool BSShaderManager_St_bEffectShaderVATSHighlight;

void RegisterRecurse_NiAVObject_bool(NiNode* apNode, bool abFlag);
void AccumulateSceneWithoutSkinnedDecals(NiCamera* apCamera, NiAVObject* apObject, BSCullingProcess& arCuller);

namespace
{
    void AccumulateVatsTarget(NiCamera* apCamera, VatsEffectTarget& arTarget, BSCullingProcess& arCuller)
    {
        for (unsigned int i = 0; i < arTarget.Objects.uiSize; ++i) {
            NiAVObject* pObject = arTarget.Objects[i];
            NiNode* pNode;
            if (pObject->GetAppCulled() && (pNode = pObject->IsNode()) != 0 && (BSShaderManager_usRenderMode == 0x21 || BSShaderManager_usRenderMode == 0x23)) {
                spAccumulator->BeginCamera(apCamera);
                RegisterRecurse_NiAVObject_bool(pNode, BSShaderManager_St_bEffectShaderVATSHighlight);
                spAccumulator->EndCamera();
            } else {
                AccumulateSceneWithoutSkinnedDecals(apCamera, arTarget.Objects[i], arCuller);
            }
        }
    }
}
}   // namespace ns_AccumulateVatsTarget

// @f4 0x1401e9fd0  shared/misc/VatsEffectControl.cpp:156
namespace ns_GetMaxSegmentCount_NiAVObject {
struct Local8;
struct Local10;

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

struct Local10
{
	void* p0;
};

void BSVisit_TraverseScenegraphGeometries_lambda_a800e53e(unsigned __int64, void*);

unsigned int GetMaxSegmentCount_NiAVObject(unsigned __int64 auiArg0)
{
	Local8 kLocal8;
	Local10 kLocal10;
	kLocal8.u0 = 0;
	if (auiArg0)
	{
	kLocal10.p0 = &kLocal8;
	BSVisit_TraverseScenegraphGeometries_lambda_a800e53e(auiArg0, &kLocal10);
	return kLocal8.u0;
	}
	return 0;
}
}   // namespace ns_GetMaxSegmentCount_NiAVObject

// @f4 0x1401ea020  shared/misc/VatsEffectControl.cpp:161
namespace ns_VatsEffectControl_lambda_a800e53e_operator_call {
struct Info
{
    uint8_t unknown000[0x2c];
    uint32_t unknown02c;
    uint8_t IsFadeNode[0xd];
    uint8_t unknown03d;
};

class BSGeometry
{
public:
    virtual void unknown000();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unknown018();
    virtual void unknown020();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void UpdatePropertyControllers();
    virtual Info* GetSegmentData();
};

struct Object
{
    uint32_t* unknown000;
};

int VatsEffectControl_lambda_a800e53e_operator_call(Object* object, BSGeometry* apGeometry)
{
    if (apGeometry)
    {
        Info* info = apGeometry->GetSegmentData();
        if (info)
        {
            uint32_t value = 1;
            if (info->unknown03d == 0)
                value = info->unknown02c;
            uint32_t* current = object->unknown000;
            if (*current > value)
                value = *current;
            *current = value;
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_VatsEffectControl_lambda_a800e53e_operator_call

// @f4 0x1401ea070  shared/misc/VatsEffectControl.cpp:177
namespace ns_GetMaxSubSegmentCount_NiAVObject {
struct ResultHolder
{
    uint32_t value;
};

class Object;
int BSVisit_TraverseScenegraphGeometries_lambda_9371c7c0(Object* object, void* visitor);

uint32_t GetMaxSubSegmentCount_NiAVObject(void* owner, uint32_t auiSegmentIndex)
{
    struct Request
    {
        void* unk00;
        uint32_t* unk08;
    };

    uint32_t result = 0;
    if (owner)
    {
        Request request;
        request.unk00 = &auiSegmentIndex;
        request.unk08 = &result;
        BSVisit_TraverseScenegraphGeometries_lambda_9371c7c0((Object*)owner, &request);
        return result;
    }
    return 0;
}
}   // namespace ns_GetMaxSubSegmentCount_NiAVObject

// @f4 0x1401ea0e0  shared/misc/VatsEffectControl.cpp:182
namespace ns_VatsEffectControl_lambda_9371c7c0_operator_call {
class BSGeometrySegmentSharedData;
struct BSGeometrySegmentData
{
    void* vtable;
    void* shape;
    const BSGeometrySegmentSharedData* spSharedData;
    const void* pSegments;
    const void* pSegmentDrawData;
    uint32_t uiNumDraws;
    uint32_t uiNumSegments;
    uint32_t uiTotalNumSegments;
    uint32_t uiTotalNumPrimitives;
    uint32_t uiSegToZeroMap;
    uint8_t bSegmentsChanged;
    bool bIgnoreSegments;
};

struct Shape;
struct ShapeVtable
{
    void (*baseMethods[59])();
    const BSGeometrySegmentData* (*getShapeKeyTable)(const Shape* shape);
};

struct Shape
{
    const ShapeVtable* vtable;
};

struct ShapeKeyVisitor
{
    const uint32_t* keyIndex;
    uint32_t* largestEntry;
};

uint32_t BSGeometrySegmentData_GetSubSegmentCount(const BSGeometrySegmentData* table, uint32_t index);

uint32_t VatsEffectControl_lambda_9371c7c0_operator_call(const ShapeKeyVisitor* visitor, const Shape* apGeometry)
{
    if (apGeometry)
    {
        const BSGeometrySegmentData* table = apGeometry->vtable->getShapeKeyTable(apGeometry);
        if (table)
        {
            const uint32_t keyCount = table->bIgnoreSegments ? 1 : table->uiNumSegments;
            const uint32_t index = *visitor->keyIndex;
            if (index < keyCount)
            {
                const uint32_t entry = BSGeometrySegmentData_GetSubSegmentCount(table, index);
                uint32_t* largest = visitor->largestEntry;
                *largest = *largest > entry ? *largest : entry;
            }
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_VatsEffectControl_lambda_9371c7c0_operator_call

// @f4 0x1401ea140  shared/misc/VatsEffectControl.cpp:201
namespace ns_GetMaxSegmentCount_VatsEffectTarget {
struct ItemCollection
{
    void* unk00;
    uint32_t flags;
    uint32_t unk0c;
    void* items;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t count;
    uint32_t unk34;
};

void BSVisit_TraverseScenegraphGeometries_lambda_a800e53e(void* element, uint32_t** valueSlot);

uint32_t GetMaxSegmentCount_VatsEffectTarget(ItemCollection* collection)
{
    uint32_t maximum = 0;
    uint32_t index = 0;

    if (collection->count > maximum)
    {
        do
        {
            void** array = (collection->flags & 0x80000000u)
                ? &collection->items
                : static_cast<void**>(collection->items);
            void* element = array[index];

            uint32_t value = 0;
            if (element != 0)
            {
                uint32_t* valueSlot = &value;
                BSVisit_TraverseScenegraphGeometries_lambda_a800e53e(element, &valueSlot);
            }

            uint32_t candidate = value;
            if (maximum > candidate)
                candidate = maximum;
            ++index;
            maximum = candidate;
        } while (index < collection->count);
    }

    return maximum;
}
}   // namespace ns_GetMaxSegmentCount_VatsEffectTarget

// @f4 0x1401ea1d0  shared/misc/VatsEffectControl.cpp:215
namespace ns_GetMaxSubSegmentCount_VatsEffectTarget {
class BSGeometrySegmentData {
public:
    uint8_t unk000[0x2c];
    uint32_t uiSegmentCount;
    uint8_t unk030[0x3d - 0x30];
    bool bHasSharedSegments;
    uint32_t GetSubSegmentCount(uint32_t auiSegment) const;
};

class BSGeometry;
class NiNode;

class NiAVObject {
public:
    virtual void Slot0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot3();
    virtual NiNode* AsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual BSGeometry* AsGeometry();
    virtual ~NiAVObject();
};

class BSGeometry : public NiAVObject {
public:
    virtual void GeomSlot0();
    virtual void GeomSlot1();
    virtual void GeomSlot2();
    virtual void GeomSlot3();
    virtual void GeomSlot4();
    virtual void GeomSlot5();
    virtual void GeomSlot6();
    virtual void GeomSlot7();
    virtual void GeomSlot8();
    virtual void GeomSlot9();
    virtual void GeomSlot10();
    virtual void GeomSlot11();
    virtual void GeomSlot12();
    virtual void GeomSlot13();
    virtual void GeomSlot14();
    virtual void GeomSlot15();
    virtual void GeomSlot16();
    virtual void GeomSlot17();
    virtual void GeomSlot18();
    virtual void GeomSlot19();
    virtual void GeomSlot20();
    virtual void GeomSlot21();
    virtual void GeomSlot22();
    virtual void GeomSlot23();
    virtual void GeomSlot24();
    virtual void GeomSlot25();
    virtual void GeomSlot26();
    virtual void GeomSlot27();
    virtual void GeomSlot28();
    virtual void GeomSlot29();
    virtual void GeomSlot30();
    virtual void GeomSlot31();
    virtual void GeomSlot32();
    virtual void GeomSlot33();
    virtual void GeomSlot34();
    virtual void GeomSlot35();
    virtual void GeomSlot36();
    virtual void GeomSlot37();
    virtual void GeomSlot38();
    virtual void GeomSlot39();
    virtual void GeomSlot40();
    virtual void GeomSlot41();
    virtual void GeomSlot42();
    virtual void GeomSlot43();
    virtual void GeomSlot44();
    virtual void GeomSlot45();
    virtual void GeomSlot46();
    virtual void GeomSlot47();
    virtual void GeomSlot48();
    virtual BSGeometrySegmentData* GetSegmentData();
};

class NiNode : public NiAVObject {
public:
    uint8_t unk008[0x128 - 0x8];
    NiAVObject** ppChildren;
    uint8_t unk130[2];
    uint16_t usChildCount;
    NiAVObject* GetAt(unsigned int auiIndex) const { return ppChildren[auiIndex]; }
};

struct VatsEffectTarget {
    uint8_t unk000[8];
    uint32_t uiObjectCapacity;
    uint32_t pad;
    union { NiAVObject** ppHeap; NiAVObject* local[4]; } Objects;
    uint32_t uiObjectCount;
};

enum VisitControl { kContinue = 0, kStop = 1 };

struct SubSegmentCounter {
    const uint32_t* pSegment;
    uint32_t* pMax;
    VisitControl operator()(BSGeometry* apGeometry) const
    {
        BSGeometrySegmentData* pData = apGeometry->GetSegmentData();
        if (pData) {
            unsigned int uiCount = 1;
            if (!pData->bHasSharedSegments)
                uiCount = pData->uiSegmentCount;
            if (*pSegment < uiCount) {
                unsigned int uiSub = pData->GetSubSegmentCount(*pSegment);
                *pMax = (*pMax > uiSub) ? *pMax : uiSub;
            }
        }
        return kContinue;
    }
};
VisitControl BSVisit_TraverseScenegraphGeometries_lambda_9371c7c0(NiAVObject* apObject, SubSegmentCounter& arFunc);

namespace {

// src: PC_PDB_2019 0x1401ea1d0
unsigned int GetMaxSubSegmentCount(VatsEffectTarget& arTarget, unsigned int auiSegmentIndex)
{
    unsigned int uiMax = 0;
    for (unsigned int i = 0; i < arTarget.uiObjectCount; ++i) {
        NiAVObject** ppObjects = reinterpret_cast<NiAVObject**>(&arTarget.Objects);
        if (!(arTarget.uiObjectCapacity & 0x80000000u))
            ppObjects = arTarget.Objects.ppHeap;
        NiAVObject* pObject = ppObjects[i];
        unsigned int uiSegment = auiSegmentIndex;
        unsigned int uiLocalMax = 0;
        if (pObject) {
            SubSegmentCounter counter = { &uiSegment, &uiLocalMax };
            VisitControl bDone = kContinue;
            if (BSGeometry* pGeometry = pObject->AsGeometry()) {
                bDone = counter(pGeometry);
            } else if (NiNode* pNode = pObject->AsNode()) {
                const unsigned int uiChildren = pNode->usChildCount;
                for (unsigned int j = 0; j < uiChildren && bDone != kStop; ++j)
                    bDone = BSVisit_TraverseScenegraphGeometries_lambda_9371c7c0(pNode->GetAt(j), counter);
            }
        }
        uiMax = (uiMax > uiLocalMax) ? uiMax : uiLocalMax;
    }
    return uiMax;
}

}
}   // namespace ns_GetMaxSubSegmentCount_VatsEffectTarget

// @f4 0x1401ea360  shared/misc/VatsEffectControl.cpp:417
namespace ns_VatsEffectControl_lambda_5eba1d33_operator_call {
class BSGeometry;
struct Object;

class BSGeometry
{

public:
	virtual void V0();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void V3();
	virtual void V4();
	virtual void IsSwitchNode();
	virtual void IsFadeNode();
	virtual void IsMultiBoundNode();
	virtual void IsGeometry();
	virtual void IsTriStrips();
	virtual void IsTriShape();
	virtual void IsDynamicTriShape();
	virtual void IsSegmentedTriShape();
	virtual void IsSubIndexTriShape();
	virtual void IsNiGeometry();
	virtual void IsNiTriBasedGeom();
	virtual void IsNiTriShape();
	virtual void IsParticlesGeom();
	virtual void IsParticleSystem();
	virtual void IsLinesGeom();
	virtual void IsLight();
	virtual void IsBhkNiCollisionObject();
	virtual void IsBhkBlendCollisionObject();
	virtual void IsBhkRigidBody();
	virtual void IsBhkLimitedHingeConstraint();
	virtual void IsbhkNPCollisionObject();
	virtual void CreateClone();
	virtual void LoadBinary();
	virtual void LinkObject();
	virtual void RegisterStreamables();
	virtual void SaveBinary();
	virtual void IsEqual();
	virtual void ProcessClone();
	virtual void PostLinkObject();
	virtual void StreamCanSkip();
	virtual void GetStreamableRTTI();
	virtual void GetBlockAllocationSize();
	virtual void GetGroup();
	virtual void SetGroup();
	virtual void IsNiControllerManager();
	virtual void UpdateControllers();
	virtual void PerformOp();
	virtual void AttachProperty();
	virtual void SetMaterialNeedsUpdate();
	virtual void SetDefaultMaterialNeedsUpdateFlag();
	virtual void SetAppCulled();
	virtual void GetObjectByName();
	virtual void SetSelectiveUpdateFlags();
	virtual void UpdateDownwardPass();
	virtual void UpdateSelectedDownwardPass();
	virtual void UpdateRigidDownwardPass();
	virtual void UpdateWorldBound();
	virtual void UpdateWorldData();
	virtual void UpdateTransformAndBounds();
	virtual void UpdateTransforms();
	virtual void PreAttachUpdate();
	virtual void PostAttachUpdate();
	virtual void OnVisible();
	virtual void UpdatePropertyControllers();
	virtual unsigned __int64 GetSegmentData();
};

struct Object
{
	unsigned __int64 u0;
};

void BSTArray_Add_BSGeometrySegmentData(unsigned __int64, unsigned __int64);

unsigned int VatsEffectControl_lambda_5eba1d33_operator_call(Object* apThis, BSGeometry* apGeometry)
{
	if (apGeometry)
	{
	unsigned __int64 r0 = apGeometry->GetSegmentData();
	unsigned __int64 v0 = r0;
	if (v0)
	{
	BSTArray_Add_BSGeometrySegmentData(apThis->u0, v0);
	}
	}
	return BSVisit::Continue;
}
}   // namespace ns_VatsEffectControl_lambda_5eba1d33_operator_call

// @f4 0x1401ea630  shared/misc/VatsEffectControl.cpp:481
namespace ns_VatsEffectControl_lambda_b31e7909_operator_call {
extern void BSGeometrySegmentFlagData_ApplyTo(uint64_t, uint64_t);

uint64_t VatsEffectControl_lambda_b31e7909_operator_call(int64_t *self,int64_t *arSegmentState)
{
  int64_t value1;
  int value2;

  if (*(char *)(*self + 0xa0) != '\0') {
    BSGeometrySegmentFlagData_ApplyTo((uint64_t)(arSegmentState + 1), (uint64_t)(*arSegmentState));
  }
  value1 = *arSegmentState;
  if ((*(char *)(value1 + 0x3d) != '\0') && (*(uint32_t *)(value1 + 0x34) > 0)) {
    value2 = 1;
  }
  else {
    value2 = *(int *)(value1 + 0x28);
  }
  *(int *)self[1] = *(int *)self[1] + value2;
  return BSContainer::Continue;
}
}   // namespace ns_VatsEffectControl_lambda_b31e7909_operator_call

// @f4 0x1401ea6a0  shared/misc/VatsEffectControl.cpp:494
namespace ns_VatsEffectControl_lambda_ae99e279_operator_call {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The segments of a geometry.  src: f4decomp_symbols.json (BSGeometrySegmentData)
class BSGeometrySegmentData {
public:
    uint32_t GetNumPrimitives(uint32_t auiSegment, uint32_t auiSubSegment) const;
};

uint32_t BSGeometrySegmentData_GetNumSegments(BSGeometrySegmentData* segmentData);

class BSGeometry;

// A scene graph object.  src: RTTI (NiAVObject), vtable slots
class Unknown_Object {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual void Unk20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual BSGeometry* IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void UpdatePropertyControllers();
    virtual BSGeometrySegmentData* GetSegmentData();
};

// A geometry.  src: RTTI (BSGeometry); GetSegmentData  src: PC_PDB_2019 0x141bb1910
class BSGeometry : public Unknown_Object {
};

// A BSTArray of segment indices on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t GetItemIndex(const uint32_t& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<uint32_t*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const uint32_t& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(uint32_t));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            new (static_cast<uint32_t*>(data) + index) uint32_t(item);
        }
    }
};

// A visitor that collects the segments of the geometries it visits (a lambda in the game's code).
class Unknown {
public:
    int VatsEffectControl_lambda_ae99e279_operator_call(Unknown_Object* apGeom) const;

    Unknown_Array* segments;
};

// Adds every segment of the geometry that has primitives and is not in the array yet; always continues.
int Unknown::VatsEffectControl_lambda_ae99e279_operator_call(Unknown_Object* apGeom) const
{
    BSGeometry* geometry = apGeom->IsTriShape();
    if (geometry) {
        BSGeometrySegmentData* segmentData = geometry->GetSegmentData();
        if (segmentData) {
            for (uint32_t i = 0; i < BSGeometrySegmentData_GetNumSegments(segmentData); ++i) {
                if (segmentData->GetNumPrimitives(i, 0xff) && segments->GetItemIndex(i) == (uint32_t)-1) {
                    segments->Add(i);
                }
            }
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_VatsEffectControl_lambda_ae99e279_operator_call

// @f4 0x1401eaa70  shared/misc/VatsEffectControl.cpp:606
namespace ns_VatsEffectControl_lambda_0194d087_operator_call {
struct ResourceHandleManager;
struct Resource;

struct ResourcePair
{
    Resource** Resources()
    {
        return reinterpret_cast<Resource**>(reinterpret_cast<uint8_t*>(this) + 0x88);
    }

    uint32_t* Handles()
    {
        return reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(this) + 0x98);
    }
};

extern ResourceHandleManager BSGraphics_gRenderer;

uint32_t BSGraphics_Renderer_GetOcclusionQueryResults(ResourceHandleManager* manager, Resource* resource,
    bool retain, bool deferred);
void BSGraphics_Renderer_DestroyOcclusionQuery(ResourceHandleManager* manager, Resource* resource);

uint32_t VatsEffectControl_lambda_0194d087_operator_call(void*, ResourcePair* const* aspTarget)
{
    Resource** resource = (*aspTarget)->Resources();
    uint32_t* handle = (*aspTarget)->Handles();

    for (size_t remaining = 2; remaining != 0; ++handle, ++resource, --remaining)
    {
        if (*resource)
            *handle = BSGraphics_Renderer_GetOcclusionQueryResults(&BSGraphics_gRenderer, *resource, false, false);

        if (*handle < UINT32_MAX)
        {
            BSGraphics_Renderer_DestroyOcclusionQuery(&BSGraphics_gRenderer, *resource);
            *resource = 0;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_VatsEffectControl_lambda_0194d087_operator_call

// @f4 0x1401eabb0  shared/misc/VatsEffectControl.cpp:720
namespace ns_ClearMask {
extern unsigned char BSGraphics_gRenderTargetManager[];
extern uint8_t ClearMaskRequested;
extern unsigned char BSGraphics_gRenderer[];

void BSGraphics_Renderer_Flush(void*);
void BSGraphics_Renderer_ClearColor(void*);
void BSGraphics_RenderTargetManager_SetCurrentRenderTarget(void*, int, uint32_t, int);

void ClearMask()
{
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(BSGraphics_gRenderTargetManager, 0, 15, BSGraphics::SRTM_CLEAR);
    BSGraphics_Renderer_ClearColor(BSGraphics_gRenderer);
    BSGraphics_Renderer_Flush(BSGraphics_gRenderer);
    ClearMaskRequested = 0;
}
}   // namespace ns_ClearMask

// @f4 0x1401eac20  shared/misc/VatsEffectControl.cpp:777
namespace ns_VatsEffectControl_lambda_ea9a6ab5_operator_call {
class BSGeometry {
public:
    uint32_t UpdateShaderProperty();
};

void BSShaderProperty_SetFlagRecurse(BSGeometry* geometry, uint32_t property, void* a, void* b, uint32_t flags);

struct GeometryList {
    __forceinline BSGeometry** GetData() {
        return (capacityAndFlags & 0x80000000) ? reinterpret_cast<BSGeometry**>(&storage) : static_cast<BSGeometry**>(storage);
    }

    uint64_t unk00;
    uint32_t capacityAndFlags;
    uint32_t unk0c;
    void* storage;
    uint8_t unk18[0x18];
    uint32_t count;
};

struct Scene;
void VatsEffectControl_RestoreOriginalSegments(GeometryList* list);
void AccumulateSceneWithoutSkinnedDecals(Scene* scene, BSGeometry* geometry, void* context);

struct GeometryUpdater {
    uint32_t VatsEffectControl_lambda_ea9a6ab5_operator_call(GeometryList** lists);

    Scene** scene;
    void* context;
};

// Refreshes every geometry's shader flags, then re-registers them.
uint32_t GeometryUpdater::VatsEffectControl_lambda_ea9a6ab5_operator_call(GeometryList** aspTarget) {
    GeometryList* list = *aspTarget;
    for (uint32_t i = 0; i < list->count; ++i) {
        BSGeometry*& geometry = list->GetData()[i];
        if (geometry) {
            BSShaderProperty_SetFlagRecurse(geometry, BSShaderProperty::BSSP_FLAG_VATS_TARGET, 0, 0, BSShaderProperty::BSSP_FLAG_COUNT);
            BSShaderProperty_SetFlagRecurse(geometry, BSShaderProperty::BSSP_FLAG_VATS_TARGET_DRAW_ALL, 0, 0, BSShaderProperty::BSSP_FLAG_COUNT);
            geometry->UpdateShaderProperty();
            VatsEffectControl_RestoreOriginalSegments(list);
        }
    }
    for (uint32_t i = 0; i < (*aspTarget)->count; ++i) {
        AccumulateSceneWithoutSkinnedDecals(*scene, (*aspTarget)->GetData()[i], context);
    }
    return BSContainer::Continue;
}
}   // namespace ns_VatsEffectControl_lambda_ea9a6ab5_operator_call

// @f4 0x1401ead40  shared/misc/VatsEffectControl.cpp:799
namespace ns_VatsEffectControl_lambda_e2eb1bd2_operator_call {

// The container of geometry pointers.
struct Container
{
    unsigned char pad08[8];
    uint32_t flags;           // 0x08
    unsigned char pad0c[4];
    void** data;              // 0x10
    unsigned char pad18[0x18];
    uint32_t count;           // 0x30
    unsigned char pad34[0x6c];
    uint8_t fieldA0;          // 0xa0
};

// The first argument holds two pointers.
struct Args
{
    void** first;             // 0x00
    void* second;             // 0x08
};

extern "C" void BSShaderProperty_SetFlagRecurse(void* geometry, uint32_t id, bool first,
                              bool second, uint32_t value);
extern "C" uint32_t BSShaderUtil_ClearRenderPasses(void* geometry);
extern "C" void VatsEffectControl_EnableVatsSegments(Container* container, void* geometry);
extern "C" void AccumulateVatsTarget(void* first, void* second, void* third);

// Updates the shader properties of every geometry in the container.
extern "C" int32_t VatsEffectControl_lambda_e2eb1bd2_operator_call(Args* args, Container** aspTarget)
{
    Container* container = *aspTarget;
    for (uint32_t i = 0; i < container->count; ++i)
    {
        void** data = (container->flags & 0x80000000u)
            ? (void**)((char*)container + 0x10)
            : container->data;
        Geometry*& geometry = *(Geometry**)&data[i];
        if (geometry != 0)
        {
            BSShaderProperty_SetFlagRecurse(geometry, BSShaderProperty::BSSP_FLAG_VATS_TARGET, true, false, BSShaderProperty::BSSP_FLAG_COUNT);
            BSShaderProperty_SetFlagRecurse(geometry, 0x3b, container->fieldA0 == 0, false, 0x40);
            BSShaderUtil_ClearRenderPasses(geometry);
            VatsEffectControl_EnableVatsSegments(container, geometry);
        }
    }

    AccumulateVatsTarget(*args->first, *aspTarget, args->second);
    return BSContainer::Continue;
}
}   // namespace ns_VatsEffectControl_lambda_e2eb1bd2_operator_call

// @f4 0x1401eae20  shared/misc/VatsEffectControl.cpp:807
namespace ns_VatsEffectControl_lambda_eeee9c5c_operator_call {
struct SceneObject;

struct SceneObjectArray
{
    void* allocator;
    uint32_t capacityFlags;
    union
    {
        SceneObject** heapEntries;
        SceneObject* inlineEntries[4];
    };
    uint32_t count;

    SceneObject*& At(uint32_t index)
    {
        SceneObject** entries = inlineEntries;
        if (!(capacityFlags & 0x80000000u))
        {
            entries = heapEntries;
        }
        return entries[index];
    }
};

void BSShaderProperty_SetFlagRecurse(SceneObject* object, uint32_t feature, bool enabled,
                   bool recursive, uint32_t scope);
void BSShaderUtil_ClearRenderPasses(SceneObject* object);
void VatsEffectControl_RestoreOriginalSegments(SceneObjectArray* objects);

uint32_t VatsEffectControl_lambda_eeee9c5c_operator_call(void* visitor, SceneObjectArray* const& aspTarget)
{
    SceneObjectArray* objects = aspTarget;
    for (uint32_t index = 0; index < objects->count; ++index)
    {
        SceneObject*& object = objects->At(index);
        if (object)
        {
            BSShaderProperty_SetFlagRecurse(object, BSShaderProperty::BSSP_FLAG_VATS_TARGET, false, false, BSShaderProperty::BSSP_FLAG_COUNT);
            BSShaderProperty_SetFlagRecurse(object, BSShaderProperty::BSSP_FLAG_VATS_TARGET_DRAW_ALL, false, false, BSShaderProperty::BSSP_FLAG_COUNT);
            BSShaderUtil_ClearRenderPasses(object);
            VatsEffectControl_RestoreOriginalSegments(objects);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_VatsEffectControl_lambda_eeee9c5c_operator_call

// @f4 0x1401eaf00  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_BSGeometrySegmentData {
// A reference-counted object the array keeps pointers to.
struct BSGeometrySegmentData {
    void* dispatch;
    long m_uiRefCount;
};

// The array's element: keeps its object alive for as long as it is stored.
struct ObjectPointer {
    BSGeometrySegmentData* object;

    explicit ObjectPointer(BSGeometrySegmentData* value) : object(value)
    {
        if (value)
            _InterlockedIncrement(&value->m_uiRefCount);
    }
};

// Allocator that keeps its items in the scrap heap's block.
// src: RTTI (the symbol map names the vtable of BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    ObjectPointer* entries;
    uint32_t capacity;
};

// A BSTArray of ObjectPointer on the scrap allocator.
struct ObjectPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends an object pointer, growing the block when needed; returns its index, or -1.
uint32_t BSTArray_Add_BSGeometrySegmentData(ObjectPointerArray* array, BSGeometrySegmentData* aP0)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array->allocator);
    uint32_t index = array->base.AddUninitialized(allocator, array->allocator.capacity,
                                                  sizeof(ObjectPointer));
    if (index != uint32_t(-1))
        new (array->allocator.entries + index) ObjectPointer(aP0);
    return index;
}
}   // namespace ns_BSTArray_Add_BSGeometrySegmentData

// @f4 0x1401eaf70  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_NiAVObject_32 {
extern uint8_t BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable[];
int BSTArrayBase_AddUninitialized(void*, void*, int, int);

struct NiAVObject {
    uint32_t flags;
    uint8_t pad4[0x4];
    void* data;
    uint8_t pad10[0x18];
    uint8_t base;
};

struct Functor {
    void* vt;
    void* alloc;
};

struct Ref {
    void* obj;
    long refCount;
};

unsigned int BSTArray_Add_NiAVObject_32(NiAVObject* self, Ref* aP0)
{
    Functor functor;
    functor.vt = &BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable;
    functor.alloc = self;
    uint32_t index = BSTArrayBase_AddUninitialized((uint8_t*)self + 0x28, &functor, self->flags & 0x7fffffff, 8);
    if (index != 0xffffffff)
    {
        Ref** slots;
        if ((self->flags & 0x80000000) != 0)
            slots = (Ref**)((uint8_t*)self + 8);
        else
            slots = (Ref**)self->data;
        Ref** slot = slots + index;
        if (slot != nullptr)
        {
            *slot = aP0;
            if (aP0 != nullptr)
                _InterlockedIncrement(&aP0->refCount);
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_NiAVObject_32

// @f4 0x1401eb3c0  bscore/bstarrayalg.h:197
namespace ns_Find_uint_ArrayEqualFunctor {
// Linear search of a dynamic array for a 32-bit key, returning its index or -1.
// src: reasoned name (shape found on 530 template instantiations)

struct Arr : BSTArrayHeapAllocator, BSTArrayBase {};

int Find_uint_ArrayEqualFunctor(const Arr* arArray, const uint32_t* arValue, uint32_t aiStartIndex)
{
    int index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->size && index == -1; ++i) {
        if (((const uint32_t*)arArray->data)[i] == *arValue)
            index = i;
    }
    return index;
}
}   // namespace ns_Find_uint_ArrayEqualFunctor

// @f4 0x1401eb410  bscore/bstarrayalg.h:220
void Find_unsigned_int_BSTArrayHeapAllocator_unsigned_int(int64_t *arArray,int *arValue)

{

  uint32_t value1;

  uint32_t index;

  int64_t index2;

  value1 = 0xffffffff;

  index = 0;

  if (*(uint32_t *)(arArray + 2) != 0) {

    index2 = 0;

    do {

      if (value1 != 0xffffffff) {

        return;

      }

      if (*(int *)(index2 + *arArray) == *arValue) {

        value1 = index;

      }

      index = index + 1;

      index2 = index2 + 4;

    } while (index < *(uint32_t *)(arArray + 2));

  }

  return;

}

// @f4 0x1401eb460  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_VatsEffectTarget(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x1401eb4b0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_0194d087 {
// src: PC_PDB_2019
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (0x141d11c50, 0x141d11cd0)
namespace BSGraphics
{
    class OcclusionQuery;

    class Renderer
    {
    public:
        uint32_t GetOcclusionQueryResults(OcclusionQuery* apQuery, bool abWait, bool abFlush);
        void DestroyOcclusionQuery(OcclusionQuery* apQuery);
    };
}

// src: reasoned from BSGraphics::Renderer singleton usage
extern BSGraphics::Renderer BSGraphics_gRenderer;

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

// src: PC_PDB_2019 (VatsEffectTarget occlusion query fields at +0x88 / +0x98)
class VatsEffectTarget
{
public:
    uint8_t uiLeadingFields[0x88];
    BSGraphics::OcclusionQuery* pOcclusionQueries[2];
    uint32_t uiOcclusionQueryResults[2];
};

typedef BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> VatsEffectTargetPtr;

// src: PC_PDB_2019 (lambda functor in VATS occlusion query polling)
struct lambda_0194d087f5da2f5649dfee8077d6979d
{
};


// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin()
    {
        T* p = 0;
        if (size != 0)
            p = static_cast<T*>(this->data);
        return iterator(p);
    }

    iterator end()
    {
        return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size);
    }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor);
};

// src: PC_PDB_2019 0x1401eb4b0
template <>
template <>
BSContainer::ForEachResult
BSTArray<VatsEffectTargetPtr, BSTArrayHeapAllocator>::ForEach<lambda_0194d087f5da2f5649dfee8077d6979d>(
    const lambda_0194d087f5da2f5649dfee8077d6979d& functor)
{
    (void)functor;
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        VatsEffectTarget* pTarget = (*it).pPtr;
        for (int i = 0; i < 2; ++i)
        {
            if (pTarget->pOcclusionQueries[i])
            {
                pTarget->uiOcclusionQueryResults[i] =
                    BSGraphics_gRenderer.GetOcclusionQueryResults(pTarget->pOcclusionQueries[i], false, false);
            }
            if (pTarget->uiOcclusionQueryResults[i] < 0xFFFFFFFFu)
            {
                BSGraphics_gRenderer.DestroyOcclusionQuery(pTarget->pOcclusionQueries[i]);
                pTarget->pOcclusionQueries[i] = 0;
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_ForEach_lambda_0194d087

// @f4 0x1401eb580  bscore/BSTArray.h:700
int VatsEffectControl_lambda_8cc7e57c_operator_call(void* visitor, void** item);

// An object holding an array of pointers after its first field.
struct ItemList {
    void* unk00;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Visits every item in turn; stops at the first visit that does not return 1 and returns its result.
int BSTArray_ForEach_BSGeometrySegmentData(ItemList* list, void* visitor)
{
    void** it = 0;
    if (list->base.size)
        it = (void**)list->allocator.data;
    void** end = 0;
    if (list->base.size)
        end = (void**)list->allocator.data + list->base.size;
    int result = 1;
    for (; it != end; ++it) {
        result = VatsEffectControl_lambda_8cc7e57c_operator_call(visitor, it);
        if (result != 1)
            break;
    }
    return result;
}

// @f4 0x1401eb5f0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_GeometrySegmentState {
// src: reasoned name unknown; kept as the placeholder.

class BSGeometrySegmentData {
public:
    uint8_t unk00[0x28];
    uint32_t uiTriangles;
    uint8_t unk2c[0x34 - 0x2c];
    uint32_t uiSubSegments;
    uint8_t unk38[0x3d - 0x38];
    bool bSingle;
};

class BSGeometrySegmentFlagData {
public:
    void ApplyTo(BSGeometrySegmentData& arData) const;
    uint8_t unk00[0x38];
};

// The state of one geometry segment.
struct SegmentState {
    BSGeometrySegmentData* pData;
    BSGeometrySegmentFlagData Flags;
};

struct VatsEffectTarget {
    uint8_t unk00[0xa0];
    bool bPartiallyLit;
};

// Applies the segment flags when asked and counts the triangles (a single-segment entry counts once).
struct CountSegments {
    VatsEffectTarget* pTarget;
    uint32_t* puiCount;

    void operator()(SegmentState& arState) const
    {
        if (pTarget->bPartiallyLit)
            arState.Flags.ApplyTo(*arState.pData);
        BSGeometrySegmentData* pData = arState.pData;
        *puiCount += (pData->bSingle && pData->uiSubSegments > 0) ? 1 : pData->uiTriangles;
    }
};

struct SegmentArray {
    SegmentState* pData;
    uint32_t uiCapacity;
    uint32_t uiPad;
    uint32_t uiSize;

    SegmentState* begin() { return uiSize == 0 ? 0 : pData; }
    SegmentState* end() { return uiSize == 0 ? 0 : pData + uiSize; }

    uint32_t BSTArray_ForEach_GeometrySegmentState(const CountSegments& arFunctor);
};

// Calls the functor on every element; always continues.
uint32_t SegmentArray::BSTArray_ForEach_GeometrySegmentState(const CountSegments& functor)
{
    for (SegmentState& rState : *this)
        functor(rState);
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_GeometrySegmentState

// @f4 0x1401eb680  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_e2eb1bd2 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int VatsEffectControl_lambda_e2eb1bd2_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_lambda_e2eb1bd2(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = VatsEffectControl_lambda_e2eb1bd2_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_e2eb1bd2

// @f4 0x1401eb6f0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_ea9a6ab5 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int VatsEffectControl_lambda_ea9a6ab5_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_lambda_ea9a6ab5(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = VatsEffectControl_lambda_ea9a6ab5_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_ea9a6ab5

// @f4 0x1401eb760  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_eeee9c5c {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int VatsEffectControl_lambda_eeee9c5c_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_lambda_eeee9c5c(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = VatsEffectControl_lambda_eeee9c5c_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_eeee9c5c

// @f4 0x1401eb7d0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_uint_BSFixedString {

struct TableValue
{
    void* object;
};

struct TableEntry
{
    TableValue value;
    FixedString key;
    TableEntry* next;
};

struct StringTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    TableEntry* chainEnd;
    void* allocator;
    TableEntry* entries;
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSFixedString_dtor(FixedString* string);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

typedef void (*EntryCleanup)(TableValue* value, FixedString* key);

void BSTScatterTableBase_KillTable_uint_BSFixedString(StringTable* table, EntryCleanup aFunctor, bool abFreeMemory)
{
    TableEntry* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->capacity;
        if (remaining)
        {
            do
            {
                --remaining;
                if (entry->next)
                {
                    aFunctor(&entry->value, &entry->key);
                    entry->next = 0;
                    BSFixedString_dtor(&entry->key);
                }
                ++entry;
            } while (remaining);
        }
        if (abFreeMemory)
        {
            TableEntry* entries = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entries, false);
            table->capacity = 0;
            table->entries = 0;
        }
    }
    else
    {
        table->capacity = 0;
    }
    table->freeCount = table->capacity;
    table->freeHint = table->capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_uint_BSFixedString

// @f4 0x1401eb8b0  bscore/bstarrayalg.h:409
namespace ns_RemoveFirstEqual_BSTSmartPointer_VatsEffectTarget_BSTSmartPointerIntrusiveRefCount_ArrayEqualFunctor {
struct SearchArray
{
    void** entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

void BSTArray_Remove_VatsEffectTarget(SearchArray* array, uint32_t index, uint32_t count);

bool RemoveFirstEqual_BSTSmartPointer_VatsEffectTarget_BSTSmartPointerIntrusiveRefCount_ArrayEqualFunctor(SearchArray* arArray, SearchValue* arValue)
{
    uint32_t count = arArray->count;
    int found = -1;
    for (uint32_t i = 0; i < count && found == -1; ++i)
    {
        if (arArray->entries[i] == arValue->value)
            found = (int)i;
    }
    if (found != -1)
        BSTArray_Remove_VatsEffectTarget(arArray, (uint32_t)found, 1);
    return found != -1;
}
}   // namespace ns_RemoveFirstEqual_BSTSmartPointer_VatsEffectTarget_BSTSmartPointerIntrusiveRefCount_ArrayEqualFunctor

// @f4 0x1401eb920  bscore/bstarrayalg.h:417
template <class T>
class PointerArray
{
public:
	void BSTArray_Remove_VatsEffectTarget(uint32_t a_index, uint32_t a_count);  // remove range
	bool RemoveFirstEqual_BSTSmartPointer_VatsEffectTarget(T* const& a_item);

	T**      data;      // 00
	uint32_t capacity;  // 08
	uint32_t pad0C;     // 0C
	uint32_t size;      // 10
};

struct ArrayItem;

template <>
bool PointerArray<ArrayItem>::RemoveFirstEqual_BSTSmartPointer_VatsEffectTarget(ArrayItem* const& a_item)
{
	uint32_t index = static_cast<uint32_t>(-1);
	for (uint32_t i = 0; i < size && index == static_cast<uint32_t>(-1); ++i) {
		if (data[i] == a_item)
			index = i;
	}
	if (index != static_cast<uint32_t>(-1))
		BSTArray_Remove_VatsEffectTarget(index, 1);
	return index != static_cast<uint32_t>(-1);
}

// @f4 0x1401eb990  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_a800e53e {
class NiNode;
class NiGeometry;

class Prop
{
public:
    char unk00[0x2C];
    unsigned int uiValue;
    char unk30[0xD];
    unsigned char ucFlag;
};

class NiAVObject
{
public:
    virtual void v00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v03();
    virtual NiNode* GetAsNiNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual NiGeometry* GetAsNiGeometry();
};

class NiGeometry : public NiAVObject
{
public:
    virtual void g09();
    virtual void g0a();
    virtual void g0b();
    virtual void g0c();
    virtual void g0d();
    virtual void g0e();
    virtual void g0f();
    virtual void g10();
    virtual void g11();
    virtual void g12();
    virtual void g13();
    virtual void g14();
    virtual void g15();
    virtual void g16();
    virtual void g17();
    virtual void g18();
    virtual void g19();
    virtual void g1a();
    virtual void g1b();
    virtual void g1c();
    virtual void g1d();
    virtual void g1e();
    virtual void g1f();
    virtual void g20();
    virtual void g21();
    virtual void g22();
    virtual void g23();
    virtual void g24();
    virtual void g25();
    virtual void g26();
    virtual void g27();
    virtual void g28();
    virtual void g29();
    virtual void g2a();
    virtual void g2b();
    virtual void g2c();
    virtual void g2d();
    virtual void g2e();
    virtual void g2f();
    virtual void g30();
    virtual void g31();
    virtual void g32();
    virtual void g33();
    virtual void g34();
    virtual void g35();
    virtual void g36();
    virtual void g37();
    virtual void g38();
    virtual void g39();
    virtual void g3a();
    virtual Prop* GetProp();
};

class NiNode : public NiAVObject
{
public:
    char unk08[0x120];
    NiAVObject** ppChildren;
    unsigned short usCapacity;
    unsigned short usChildCount;
};

namespace BSVisit
{
enum BSVisitControl
{
    CONTINUE = 0,
    STOP = 1
};

template <class Visitor>
BSVisitControl TraverseScenegraphGeometries(NiAVObject* apAVObject, const Visitor& visitor);
}

struct VatsLambda
{
    unsigned int* pMax;

    BSVisit::BSVisitControl operator()(NiGeometry* apGeom) const
    {
        Prop* pProp = apGeom->GetProp();
        if (pProp)
        {
            unsigned int uiValue = 1;
            if (!pProp->ucFlag)
            {
                uiValue = pProp->uiValue;
            }
            *pMax = (*pMax > uiValue) ? *pMax : uiValue;
        }
        return BSVisit::CONTINUE;
    }
};

// src: PC_PDB_2019 0x1401eb990
template <>
BSVisit::BSVisitControl BSVisit::TraverseScenegraphGeometries<VatsLambda>(NiAVObject* apAVObject, const VatsLambda& visitor)
{
    BSVisit::BSVisitControl eControl = BSVisit::CONTINUE;
    if (apAVObject)
    {
        NiGeometry* pGeom = apAVObject->GetAsNiGeometry();
        if (pGeom)
        {
            eControl = visitor(pGeom);
        }
        else
        {
            NiNode* pNode = apAVObject->GetAsNiNode();
            if (pNode)
            {
                unsigned int uiCount = pNode->usChildCount;
                for (unsigned int i = 0; i < uiCount; ++i)
                {
                    if (eControl == BSVisit::STOP)
                        break;
                    NiAVObject* pChild = pNode->ppChildren[i];
                    eControl = TraverseScenegraphGeometries(pChild, visitor);
                }
            }
        }
    }
    return eControl;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_a800e53e

// @f4 0x1401eba60  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_5eba1d33 {
struct NiNode;
struct BSGeometry;
struct BSScrapArray;

enum BSVisitControl : uint32_t {
    BSVisitControl_Continue = 0,
    BSVisitControl_Stop = 1,
};

struct NiAVObject {
    virtual void VFunc00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void VFunc18();
    virtual NiNode* IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
};

struct BSGeometry {
    virtual void VFunc00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void VFunc18();
    virtual void VFunc20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void UpdatePropertyControllers();
    virtual BSGeometrySegmentData* GetSegmentData();
};


struct NiNode {
    uint8_t baseData[0x128];
    NiPointer<NiAVObject>* children;
    uint16_t arraySize;
    uint16_t childCount;

    NiAVObject* GetAt(uint32_t index) const {
        return children[index];
    }
};

extern uint32_t BSTArray_Add_BSGeometrySegmentData(BSScrapArray* array, BSGeometrySegmentData* segmentData);

struct SegmentCollectorVisitor {
    BSScrapArray* segments;

    BSVisitControl operator()(BSGeometry* geometry) const {
        BSGeometrySegmentData* segmentData = geometry->GetSegmentData();
        if (segmentData) {
            BSTArray_Add_BSGeometrySegmentData(segments, segmentData);
        }
        return BSVisitControl_Continue;
    }
};

BSVisitControl BSVisit_TraverseScenegraphGeometries_lambda_5eba1d33(NiAVObject* apAVObject, const SegmentCollectorVisitor& visitor)
{
    BSVisitControl result = BSVisitControl_Continue;
    if (apAVObject) {
        BSGeometry* geometry = apAVObject->IsGeometry();
        if (geometry) {
            result = visitor(geometry);
        } else {
            NiNode* node = apAVObject->IsNode();
            if (node) {
                uint32_t count = node->childCount;
                for (uint32_t i = 0; i < count && result != BSVisitControl_Stop; ++i) {
                    NiAVObject* child = node->GetAt(i);
                    result = BSVisit_TraverseScenegraphGeometries_lambda_5eba1d33(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_5eba1d33

// @f4 0x1401ebb20  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_ae99e279 {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int VatsEffectControl_lambda_ae99e279_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_ae99e279(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->AsLeaf()) {
            result = VatsEffectControl_lambda_ae99e279_operator_call(visitor, leaf);
        } else if (Node* node = apAVObject->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_ae99e279(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_ae99e279

// @f4 0x1401ebbe0  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_9371c7c0 {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int VatsEffectControl_lambda_9371c7c0_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_9371c7c0(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->AsLeaf()) {
            result = VatsEffectControl_lambda_9371c7c0_operator_call(visitor, leaf);
        } else if (Node* node = apAVObject->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_9371c7c0(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_9371c7c0

// @f4 0x1401ebca0  bscore/BSScrapArray.inl:35
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSScrapArray_NiPointer_BSGeometrySegmentData_ctor {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_NiPointer_BSGeometrySegmentData_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t auiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, auiReserveSize, 8);
    return storage;
}
}   // namespace ns_BSScrapArray_NiPointer_BSGeometrySegmentData_ctor
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1401ebd10  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_GeometrySegmentState {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_GeometrySegmentState(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_GeometrySegmentState

// @f4 0x1401ebd30  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTSmartPointer_VatsEffectTarget {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTSmartPointer_VatsEffectTarget(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTSmartPointer_VatsEffectTarget

// @f4 0x1401ebd50  bscore/BSTArray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSTArray_NiPointer_BSGeometrySegmentData_BSScrapArrayAllocator_ctor {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_NiPointer_BSGeometrySegmentData_BSScrapArrayAllocator_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t aiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, aiReserveSize, 8);
    return storage;
}
}   // namespace ns_BSTArray_NiPointer_BSGeometrySegmentData_BSScrapArrayAllocator_ctor
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1401ebdc0  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiPointer_NiAVObject_BSTSmallArrayHeapAllocator_32_ctor {
void BSTArrayBase_ctor(uint8_t* object);

struct Object
{
    uint32_t unknown000;
    uint8_t unknown004[0x24];
    uint8_t unknown028;
};

Object* BSTArray_NiPointer_NiAVObject_BSTSmallArrayHeapAllocator_32_ctor(Object* object)
{
    object->unknown000 = 0x80000000;
    BSTArrayBase_ctor(&object->unknown028);
    return object;
}
}   // namespace ns_BSTArray_NiPointer_NiAVObject_BSTSmallArrayHeapAllocator_32_ctor

// @f4 0x1401ebf60  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_NiPointer_NiAVObject_4_ctor {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_NiPointer_NiAVObject_4_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x28);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_NiPointer_NiAVObject_4_ctor

// @f4 0x1401ec030  gamebryo/corelibs/nimain/BSGeometrySegmentData.h:52
namespace ns_BSGeometrySegmentFlagData_ctor_VatsEffectControl {
// src: reasoned name (initializes a handler and copies the settings from another).

extern "C" char BSTScatterTableKernel_deadbeef_uint_BSFixedString[];
extern "C" void* BSFixedString_ctor(void* result);
extern "C" void BSGeometrySegmentFlagData_operator_assign(void* self, const void* other);

struct BSFixedString
{
    uint8_t m_auPad00[0x40];
};

struct BSGeometrySegmentFlagData
{
    uint8_t m_auPad00[0x0c];
    int32_t SegmentDeltas_uiSize;                 // 0x0c
    int32_t SegmentDeltas_uiFree;                 // 0x10
    int32_t SegmentDeltas_uiLastFree;                 // 0x14
    void* SegmentDeltas_pTerminator;                   // 0x18
    uint8_t m_auPad20[0x08];
    void* SegmentDeltas_pTable;                   // 0x28
    BSFixedString BaseBoneName;    // 0x30
};

BSGeometrySegmentFlagData* BSGeometrySegmentFlagData_ctor(BSGeometrySegmentFlagData* self, const BSGeometrySegmentFlagData& arOther)
{
    self->SegmentDeltas_uiSize = 0;
    self->SegmentDeltas_uiFree = 0;
    self->SegmentDeltas_uiLastFree = 0;
    self->SegmentDeltas_pTerminator = BSTScatterTableKernel_deadbeef_uint_BSFixedString;
    self->SegmentDeltas_pTable = 0;
    BSFixedString_ctor(&self->BaseBoneName);
    BSGeometrySegmentFlagData_operator_assign(self, &arOther);
    return self;
}
}   // namespace ns_BSGeometrySegmentFlagData_ctor_VatsEffectControl

// @f4 0x1401ec080  gamebryo/corelibs/nimain/BSGeometrySegmentData.h:51
namespace ns_BSGeometrySegmentFlagData_ctor_VatsEffectControl_2 {
// The end marks of the hash maps.  src: reasoned (.data)
extern uint32_t BSTScatterTableKernel_deadbeef_uint_BSFixedString;

// A hash map with open chains in one block. Each map type has its own end mark.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned
template <uint32_t* Sentinel>
struct BSTHashMap {
    BSTHashMap() : capacity(0), free(0), lastFree(0), sentinel(Sentinel), entries(0) {}

    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint32_t* sentinel;
    uint64_t unknown20;
    void* entries;
};

// A string kept once in the engine's string table.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);

    const char* data;
};

// The empty string.  src: reasoned (.data)
extern BSFixedString BSGeometrySegmentFlagData_SegmentBoneDisabledC;

// The flags of a geometry's segments, by segment.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSGeometrySegmentFlagData {
public:
    BSGeometrySegmentFlagData();

    BSTHashMap<&BSTScatterTableKernel_deadbeef_uint_BSFixedString> flags;
    BSFixedString name;
};

// src: modding community (Buffout 4 PDB)
BSGeometrySegmentFlagData::BSGeometrySegmentFlagData() : name(BSGeometrySegmentFlagData_SegmentBoneDisabledC)
{
}
}   // namespace ns_BSGeometrySegmentFlagData_ctor_VatsEffectControl_2

// @f4 0x1401ec0c0
namespace ns_VatsEffectTarget_GeometrySegmentState_ctor {
// The engine's interned string; its copy constructor lives in the shared
// symbol map.  src: reasoned name (shared symbol map)
class BSFixedString
{
public:
    void* data;  // 0x00

    __declspec(nothrow) BSFixedString(const BSFixedString& aOther);
};

#pragma pack(push, 4)
// The object being constructed.  src: reasoned name
struct Self
{
    void* m_p0;             // 0x00
    char pad008[0x0c];      // 0x08
    void* m_p14;            // 0x14
    unsigned int m_u1c;     // 0x1c
    void* m_p20;            // 0x20
    char pad028[0x08];      // 0x28
    void* m_p30;            // 0x30
    BSFixedString m_str38;  // 0x38

    Self();
};
#pragma pack(pop)

// The initial vtable and string.  src: reasoned name
extern "C" char BSTScatterTableKernel_deadbeef_uint_BSFixedString[];
extern "C" char BSGeometrySegmentFlagData_SegmentBoneDisabledC[];

// Initialises the object.
// src: reasoned name
Self::Self()
    : m_p0(NULL),
      m_p14(NULL),
      m_u1c(0),
      m_p20(BSTScatterTableKernel_deadbeef_uint_BSFixedString),
      m_p30(NULL),
      m_str38(*(const BSFixedString*)BSGeometrySegmentFlagData_SegmentBoneDisabledC)
{
}
}   // namespace ns_VatsEffectTarget_GeometrySegmentState_ctor

// @f4 0x1401ec110  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_GeometrySegmentState {
struct Object;
struct Object2;
struct NiRefObject;

struct Object
{
    Object2* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    NiRefObject* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


void BSTScatterTableBase_dtor_uint_BSFixedString(void*);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(Object*);
void BSTArrayHeapAllocator_dtor(Object*);
void BSFixedString_dtor(void*);

void BSTArray_dtor_GeometrySegmentState(Object* apArg1)
{
    Object2* value13;
    value13 = apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object2* value11 = apArg1->m0;
        if (apArg1->m10 != 0)
        {
            int value2;
            value2 = apArg1->m10;
            unsigned __int64 cur = (unsigned int)value2;
            Object2* cur2 = (Object2*)(apArg1->m0);
            void* cur3 = (&apArg1->m0->m10);
            do
            {
                BSFixedString_dtor((bool*)cur3 + 0x28);
                BSTScatterTableBase_dtor_uint_BSFixedString(cur3);
                if (cur2->m0 != 0)
                {
                    NiRefObject* __restrict value9 = cur2->m0;
                    long count0;
                    count0 = _InterlockedDecrement((long*)&cur2->m0->m_uiRefCount);
                    if (!count0)
                    {
                        value9->DeleteThis();
                    }
                }
                cur2 = (Object2*)((uint8_t*)cur2 + 0x40);
                cur3 = (uint8_t*)cur3 + 0x40;
                cur = cur - 1;
            } while (0 != (cur));
            value11 = cur2;
        }
        BSTArrayHeapAllocator_Deallocate(apArg1);
        apArg1->m10 = 0;
        value13 = value11;
    }
    BSTArrayBase_dtor(&apArg1->m10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace ns_BSTArray_dtor_GeometrySegmentState

// @f4 0x1401ec1b0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTSmartPointer_VatsEffectTarget {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

void BSTArray_Clear_BSTSmartPointer_VatsEffectTarget(Object* object, bool flag);
void BSTArrayBase_dtor(uint8_t* field);
void BSTArrayHeapAllocator_dtor(Object* object);

void BSTArray_dtor_BSTSmartPointer_VatsEffectTarget(Object* object)
{
    BSTArray_Clear_BSTSmartPointer_VatsEffectTarget(object, true);
    BSTArrayBase_dtor(&object->unknown010);
    BSTArrayHeapAllocator_dtor(object);
}
}   // namespace ns_BSTArray_dtor_BSTSmartPointer_VatsEffectTarget

// @f4 0x1401ec1e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPointer_BSGeometrySegmentData_BSScrapArrayAllocator_dtor {

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);


// BSTArray<NiPointer<BSGeometrySegmentData>, BSScrapArrayAllocator>
struct NiPointerBSGeometrySegmentDataArray : BSScrapArrayAllocator, BSTArrayBase {
    void BSTArray_NiPointer_BSGeometrySegmentData_BSScrapArrayAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: releases every item, frees the block, then runs the base destructor.
void NiPointerBSGeometrySegmentDataArray::BSTArray_NiPointer_BSGeometrySegmentData_BSScrapArrayAllocator_dtor()
{
    if (data) {
        NiPointer<BSGeometrySegmentData>* items = (NiPointer<BSGeometrySegmentData>*)data;
        uint32_t count = size;
        for (uint32_t i = 0; i < count; i++) {
            items[i].~NiPointer<BSGeometrySegmentData>();
        }
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSTArray_NiPointer_BSGeometrySegmentData_BSScrapArrayAllocator_dtor

// @f4 0x1401ec250  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPointer_NiAVObject_BSTSmallArrayHeapAllocator_32_dtor {
// src: PC_PDB_2019 0x1401ec250
// BSTArray<NiPointer<NiAVObject>, BSTSmallArrayHeapAllocator<32> >::~BSTArray() (Shared/misc/VatsEffectControl.cpp):
// releases the elements, frees the storage and the BSTArrayBase part.

// BSTArrayBase destructor (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);


// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

template class BSTArray<NiPointer<NiAVObject>, BSTSmallArrayHeapAllocator<32> >;
}   // namespace ns_BSTArray_NiPointer_NiAVObject_BSTSmallArrayHeapAllocator_32_dtor

// @f4 0x1401ec390  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_uint_BSFixedString {
struct PoolEntry2;
struct PoolTable2;

void BSTScatterTableKernel_NoOpFunctor_uint_BSFixedString(void*, void*);
void BSFixedString_dtor(void*);
void MemoryManager_Deallocate(uint64_t*, void*, int);
void MemoryManager_UpdateInitState(uint64_t*, int*);

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct PoolTable2
{
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    PoolEntry2* entries;
};

struct PoolEntry2
{
    uint64_t unk00;
    uint64_t unk08;
    int64_t unk10;
};

void BSTScatterTableBase_dtor_uint_BSFixedString(void* tablePtr)
{
    PoolTable2* table = (PoolTable2*)tablePtr;
    PoolEntry2* entry = table->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = table->count;
        if (remaining != 0)
        {
            do
            {
                --remaining;
                if (entry->unk10 != 0)
                {
                    BSTScatterTableKernel_NoOpFunctor_uint_BSFixedString(entry, &entry->unk08);
                    entry->unk10 = 0;
                    BSFixedString_dtor(&entry->unk08);
                }
                ++entry;
            } while (remaining != 0);
        }
        PoolEntry2* released = table->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, released, 0);
        table->count = 0;
        table->unk08 = 0;
        table->entries = nullptr;
        table->unk0c = 0;
    }
    else
    {
        table->count = 0;
        table->unk08 = 0;
        table->unk0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_uint_BSFixedString

// @f4 0x1401ec4d0  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_VatsEffectTarget_BSTSmartPointerIntrusiveRefCount_dtor {
struct OwnedObject;

// Allocator instance used for the block and the lock word that guards it.
extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void VatsEffectTarget_dtor(OwnedObject*);
void MemoryManager_UpdateInitState(uint64_t*,int*);
void MemoryManager_Deallocate(uint64_t*,void*,int);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void BSTSmartPointer_VatsEffectTarget_BSTSmartPointerIntrusiveRefCount_dtor(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    VatsEffectTarget_dtor((OwnedObject*)object);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState((uint64_t*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate((uint64_t*)&MemoryManager_Instance_cbuffer, object, false);
}
}   // namespace ns_BSTSmartPointer_VatsEffectTarget_BSTSmartPointerIntrusiveRefCount_dtor

// @f4 0x1401ec530  gamebryo/corelibs/nimain/nismartpointer.h:119
namespace ns_NiPointer_BSGeometrySegmentData_dtor {
struct NiRefObject
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long m_uiRefCount;
};

void NiPointer_BSGeometrySegmentData_dtor(NiRefObject** apObject)
{
	NiRefObject* pObject = *apObject;
	if (pObject && _InterlockedDecrement(&pObject->m_uiRefCount) == 0)
		pObject->DeleteThis();
}
}   // namespace ns_NiPointer_BSGeometrySegmentData_dtor

// @f4 0x1401ec550
namespace ns_BSGeometrySegmentFlagData_dtor {
uint64_t BSFixedString_dtor(uint64_t);
uint64_t BSTScatterTableBase_dtor_uint_BSFixedString(uint64_t);

uint64_t BSGeometrySegmentFlagData_dtor(uint64_t self)
{
    BSFixedString_dtor((self + 0x30));
    return BSTScatterTableBase_dtor_uint_BSFixedString(self + 0x8);
}
}   // namespace ns_BSGeometrySegmentFlagData_dtor

// @f4 0x1401ec570
namespace ns_VatsEffectTarget_GeometrySegmentState_dtor {
uint64_t BSFixedString_dtor(uint64_t);
uint64_t BSTScatterTableBase_dtor_uint_BSFixedString(uint64_t);
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

uint64_t VatsEffectTarget_GeometrySegmentState_dtor(uint64_t self)
{
    BSFixedString_dtor((self + 0x38));
    const uint64_t callResult2 = BSTScatterTableBase_dtor_uint_BSFixedString(self + 0x10);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self);
    if (value3 == 0) {
        return callResult2;
    }
    const uint32_t atomicValue4 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value3 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue4 != 0) {
        return callResult2;
    }
    return reinterpret_cast<NiRefObject*>(value3)->DeleteThis();
}
}   // namespace ns_VatsEffectTarget_GeometrySegmentState_dtor

// @f4 0x1401ec5c0  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_BSGeometrySegmentData_operator_assign_VatsEffectControl(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}

// @f4 0x1401ec790
namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_32 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTArrayBase_IAllocatorFunctor_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_32(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTArrayBase_IAllocatorFunctor_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_32

// @f4 0x1401ec7e0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_VatsEffectControl {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_VatsEffectControl(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor((char*)apArg1 + 8, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_VatsEffectControl

// @f4 0x1401ec850
namespace ns_BSTSmartPointer_scalar_deleting_dtor_VatsEffectTarget {
// Releases the object held by a smart pointer and reports the release to the
// allocation tracker.  The tracker is bypassed while its state is 2.

extern "C" {
void VatsEffectTarget_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* tracker, void* state);
void MemoryManager_Deallocate(void* tracker, void* ptr, void* tag);
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
}

extern "C" long _InterlockedDecrement(volatile long* value);

struct VatsEffectTarget {
    long uiRefCount;
};

struct ManagedPointer {
    VatsEffectTarget* object;

    ManagedPointer* BSTSmartPointer_scalar_deleting_dtor_VatsEffectTarget(unsigned int flags);
};

ManagedPointer* ManagedPointer::BSTSmartPointer_scalar_deleting_dtor_VatsEffectTarget(unsigned int flags) {
    VatsEffectTarget* object = this->object;
    if (object) {
        if (_InterlockedDecrement(&object->uiRefCount) == 0) {
            VatsEffectTarget_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
        }
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_VatsEffectTarget

// @f4 0x1401ec8f0
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace ns_NiPointer_BSGeometrySegmentData_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** NiPointer_BSGeometrySegmentData_scalar_deleting_dtor(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_NiPointer_BSGeometrySegmentData_scalar_deleting_dtor
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x1401ec960
namespace ns_VatsEffectTarget_GeometrySegmentState_scalar_deleting_dtor {
struct GeometrySegmentState;
struct BSGeometrySegmentData;

struct GeometrySegmentState
{
    BSGeometrySegmentData* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
    uint8_t pad11[0x27];
    unsigned char m38; // +0x38
};

struct BSGeometrySegmentData
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSTScatterTableBase_dtor_uint_BSFixedString(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*, int);

void* VatsEffectTarget_GeometrySegmentState_scalar_deleting_dtor(GeometrySegmentState* apArg1, int apArg2)
{
    BSFixedString_dtor(&apArg1->m38, apArg2);
    BSTScatterTableBase_dtor_uint_BSFixedString(&apArg1->m10);
    if (apArg1->m0 != 0)
    {
        BSGeometrySegmentData* value3 = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m_uiRefCount) == 0)
        {
            value3->DeleteThis();
        }
    }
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
}   // namespace ns_VatsEffectTarget_GeometrySegmentState_scalar_deleting_dtor

// @f4 0x1401ec9e0
namespace ns_VatsEffectTarget_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void VatsEffectTarget_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* VatsEffectTarget_scalar_deleting_dtor(void* object, uint32_t flags)
{
    VatsEffectTarget_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_VatsEffectTarget_scalar_deleting_dtor

// @f4 0x1401ecaf0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_VatsEffectTarget {
// The reference count that BSTSmartPointerIntrusiveRefCount uses.  src: modding community (Buffout 4 PDB)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class VatsEffectTarget : public BSIntrusiveRefCounted {
};

// The policy of BSTSmartPointer for objects that carry their own count.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* object) { _InterlockedIncrement(&object->refCount); }
};

// A counted reference.  src: modding community (Buffout 4 PDB)
template <class T, template <class> class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other)
        : object(other.object)
    {
        if (other.object) {
            RefManager<T>::Acquire(other.object);
        }
    }

    T* object;
};

typedef BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> VatsEffectTargetPtr;

// BSTArray<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct VatsEffectTargetPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const VatsEffectTargetPtr& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t VatsEffectTargetPtrArray::Add(const VatsEffectTargetPtr& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(VatsEffectTargetPtr));
    if (index != (uint32_t)-1) {
        new (&static_cast<VatsEffectTargetPtr*>(data)[index]) VatsEffectTargetPtr(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_VatsEffectTarget

// @f4 0x1401ecb60  bscore/BSTArray.inl:584
namespace ns_BSTArray_NiPointer_NiAVObject_BSTSmallArrayHeapAllocator_32_Add {
// src: PC_PDB_2019 0x1401ecb60
// BSTArray<NiPointer<NiAVObject>, BSTSmallArrayHeapAllocator<32> >::Add: appends one reference to the array and
// returns its index, or 0xFFFFFFFF when the array could not grow.


// The engine's reference-counting pointer.
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& rhs)
    {
        m_pObject = rhs.m_pObject;
        T* pObject = rhs.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
        return *this;
    }

    T* m_pObject;   // 0x00
};

// The block a BSTArray draws its elements from: the count at +0 carries a flag in its top bit that says the
// elements sit in the 32-byte inline buffer at +8 instead of in a heap block.
template <uint32_t SIZE>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t GetCount() const { return m_uiCount & 0x7FFFFFFF; }

    void* GetData()
    {
        if (m_uiCount & 0x80000000)
            return m_inlineData;
        return m_pData;
    }

    uint32_t m_uiCount;      // 0x00
    uint32_t m_uiUnknown04;  // 0x04
    union
    {
        void* m_pData;             // 0x08
        char m_inlineData[SIZE];   // 0x08
    };
};

// The engine's dynamic array: the allocator's state comes first, the element count after it.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int Add(const T& aValue);
};

template <class T, class Allocator>
unsigned int BSTArray<T, Allocator>::Add(const T& aValue)
{
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    uint32_t index = BSTArrayBase::AddUninitialized(functor, GetCount(), sizeof(T));
    if (index != 0xFFFFFFFF)
    {
        T* pItem = &static_cast<T*>(GetData())[index];
        if (pItem)
            *pItem = aValue;
    }
    return index;
}

template class BSTArray<NiPointer<NiAVObject>, BSTSmallArrayHeapAllocator<32> >;
}   // namespace ns_BSTArray_NiPointer_NiAVObject_BSTSmallArrayHeapAllocator_32_Add

// @f4 0x1401ecbf0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_GeometrySegmentState {
struct VatsEffectTarget_GeometrySegmentState;  // VatsEffectTarget::GeometrySegmentState

// BSTArray<VatsEffectTarget::GeometrySegmentState, BSTArrayHeapAllocator>
struct VatsEffectTarget_GeometrySegmentStateArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t VatsEffectTarget_GeometrySegmentStateArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 64  /* sizeof(VatsEffectTarget::GeometrySegmentState) */);
}
}   // namespace ns_BSTArray_AddUninitialized_GeometrySegmentState

// @f4 0x1401ecc30  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTSmartPointer_VatsEffectTarget {
struct BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSTSmartPointer_VatsEffectTarget

// @f4 0x1401ecc70  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSGeometrySegmentData {
struct NiPointerBSGeometrySegmentData;  // NiPointer<BSGeometrySegmentData>
class ScrapHeap;

// BSTArray<NiPointer<BSGeometrySegmentData>, BSScrapArrayAllocator>
struct NiPointerBSGeometrySegmentDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBSGeometrySegmentDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BSGeometrySegmentData>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSGeometrySegmentData

// @f4 0x1401eccb0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_NiAVObject_32 {
struct NiPointerNiAVObject;  // NiPointer<NiAVObject>

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<NiPointer<NiAVObject>, BSTSmallArrayHeapAllocator<32>>
struct NiPointerNiAVObjectArraySmall32 : BSTSmallArrayHeapAllocator<32>, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerNiAVObjectArraySmall32::AddUninitialized()
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32>> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<NiAVObject>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_NiAVObject_32

// @f4 0x1401eccf0  bscore/BSTArray.h:838
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_Allocate {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_Allocate(Obj* self, int auiSize, int auiElemSize) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, auiSize, auiElemSize, 32); }
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_Allocate

// @f4 0x1401ecd00  bscore/BSTSmallArray.inl:36
namespace ns_BSTSmallArrayHeapAllocator_32_Allocate {
void BSTSmallArrayHeapAllocatorCore_Allocate(void*, void*, void*, int);

void BSTSmallArrayHeapAllocator_32_Allocate(void* apArg1, void* auiMinNewSize, void* auiElemSize)
{
    BSTSmallArrayHeapAllocatorCore_Allocate(apArg1, auiMinNewSize, auiElemSize, 0x20);
}
}   // namespace ns_BSTSmallArrayHeapAllocator_32_Allocate

// @f4 0x1401ecd10  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_GeometrySegmentState {
struct Object;
struct Object2;
struct NiRefObject;

struct Object
{
    Object2* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    NiRefObject* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


void BSTScatterTableBase_dtor_uint_BSFixedString(void*);
void BSTArrayHeapAllocator_Deallocate(Object*);
void BSFixedString_dtor(void*);

void BSTArray_Clear_GeometrySegmentState(Object* apArg1, unsigned char abFreeMemory)
{
    Object2* value13 = apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object2* value11 = apArg1->m0;
        if (apArg1->m10 != 0)
        {
            void* value = apArg1->m0;
            int value2 = apArg1->m10;
            void* value3 = &apArg1->m0->m10;
            Object2* cur = (Object2*)value;
            void* cur2 = value3;
            unsigned __int64 cur3 = (unsigned int)value2;
            do
            {
                BSFixedString_dtor((uint8_t*)cur2 + 0x28);
                BSTScatterTableBase_dtor_uint_BSFixedString(cur2);
                NiRefObject* hoist0 = cur->m0;
                if (hoist0 != 0)
                {
                    NiRefObject* value9 = hoist0;
                    long fc_t1 = _InterlockedDecrement ( ( long * ) & cur -> m0 -> m_uiRefCount ) ;
                    if ( fc_t1 == 0 ) {
                        value9->DeleteThis();
                    }
                }
                cur = (Object2*)((uint8_t*)cur + 0x40);
                cur2 = (uint8_t*)cur2 + 0x40;
                cur3 = cur3 - 1;
            } while ((cur3) != 0);
            value11 = cur;
        }
        if (abFreeMemory != 0)
        {
            BSTArrayHeapAllocator_Deallocate(apArg1);
        }
        apArg1->m10 = 0;
        value13 = value11;
    }
}
}   // namespace ns_BSTArray_Clear_GeometrySegmentState

// @f4 0x1401ecda0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTSmartPointer_VatsEffectTarget {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned); // frees a block

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// An object with an intrusive reference count at 0x00.
struct Counted
{
    void VatsEffectTarget_dtor(); // destructor

    volatile long refCount; // 0x00
};

// A heap array of counted pointers.
struct Array : BSTArrayHeapAllocator, BSTArrayBase
{
    void BSTArray_Clear_BSTSmartPointer_VatsEffectTarget(bool freeMemory);
};

// Releases every element, then empties the array (and frees its storage when asked).
void Array::BSTArray_Clear_BSTSmartPointer_VatsEffectTarget(bool abFreeMemory)
{
    Counted** items = static_cast<Counted**>(data);
    if (items)
    {
        uint32_t count = size;
        if (count)
        {
            uint64_t remaining = count;
            do
            {
                Counted* item = *items;
                if (item && _InterlockedDecrement(&item->refCount) == 0)
                {
                    item->VatsEffectTarget_dtor();
                    MemoryManager_Deallocate(&MemoryManager::GetSingleton(), item, false);
                }
                ++items;
            } while (--remaining);
        }
        if (abFreeMemory)
        {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTSmartPointer_VatsEffectTarget

// @f4 0x1401ece50  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPointer_BSGeometrySegmentData_BSScrapArrayAllocator_Clear {
struct NiRefObject {
    virtual void DeleteThis();
    virtual void DeleteThisWithFlag();
    uint32_t m_uiRefCount;

    uint32_t DecRefCount()
    {
        uint32_t count = static_cast<uint32_t>(_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)));
        if (count == 0) {
            DeleteThisWithFlag();
        }
        return count;
    }
};

struct RefCountedArray {
    uint64_t field_00;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSScrapArrayAllocator_Deallocate(void*);

void BSTArray_NiPointer_BSGeometrySegmentData_BSScrapArrayAllocator_Clear(RefCountedArray* array, bool abFreeMemory)
{
    if (array->allocator.data) {
        uint32_t count = array->base.size;
        if (count != 0) {
            size_t remaining = count;
            NiRefObject** entry = static_cast<NiRefObject**>(array->allocator.data);
            do {
                NiRefObject* object = *entry;
                if (object) {
                    object->DecRefCount();
                }
                ++entry;
            } while (--remaining != 0);
        }
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(array);
        }
        array->base.size = 0;
    }
}
}   // namespace ns_BSTArray_NiPointer_BSGeometrySegmentData_BSScrapArrayAllocator_Clear

// @f4 0x1401eced0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPointer_NiAVObject_BSTSmallArrayHeapAllocator_32_Clear {
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    bool IsLocal() const { return (capacity >> 31) != 0; }

    uint32_t capacity;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    void* GetData() { return IsLocal() ? local : heap; }

    union {
        void* heap;
        char local[N];
    };
};

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    volatile long refCount;
};

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiPointerNiAVObject {
public:
    ~NiPointerNiAVObject() throw()
    {
        NiAVObject* p = object;
        if (p && AtomicDecrement(&p->refCount) == 0)
            p->DeleteThis();
    }
    NiAVObject* object;
};

class SmallArray : public BSTSmallArrayHeapAllocator<32>, public BSTArrayBase {
public:
    void Clear(bool abFreeMemory);
};

// src: PC_PDB_2019 0x1401eced0
void SmallArray::Clear(bool abFreeMemory)
{
    NiPointerNiAVObject* data = (NiPointerNiAVObject*)GetData();
    if (data) {
        uint32_t count = size;
        NiPointerNiAVObject* it = (NiPointerNiAVObject*)GetData();
        if (count) {
            size_t n = count;
            do {
                it->~NiPointerNiAVObject();
                ++it;
                --n;
            } while (n);
        }
        if (abFreeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace ns_BSTArray_NiPointer_NiAVObject_BSTSmallArrayHeapAllocator_32_Clear

// @f4 0x1401ecf90  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_VatsEffectTarget {

class BSFixedString;
extern void BSFixedString_ctor_2(BSFixedString*, const BSFixedString&) throw();
class BSFixedString {
    const char* entry;
public:
    BSFixedString(const BSFixedString& other) { BSFixedString_ctor_2(this, other); }
};
extern const BSFixedString BSGeometrySegmentFlagData_SegmentBoneDisabledC;
extern const unsigned char BSTScatterTableKernel_deadbeef_uint_BSFixedString;
struct SegmentMap {
    unsigned allocatorState;
    unsigned capacity, freeCount, freeOffset;
    const void* sentinel;
    void* allocator;
    void* entries;
    SegmentMap() : capacity(0), freeCount(0), freeOffset(0), sentinel(&BSTScatterTableKernel_deadbeef_uint_BSFixedString), entries(0) {}
};

struct NamedSegment {
    unsigned char state[8];
    SegmentMap segment;
    BSFixedString name;
    NamedSegment() : name(BSGeometrySegmentFlagData_SegmentBoneDisabledC) {}
};

class VatsEffectTarget {
public:
    struct GeometrySegmentState {
        NiPointer<NiAVObject> geometry;
        NamedSegment segment;
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x1401ecf90
void BSTArray<VatsEffectTarget::GeometrySegmentState, BSTArrayHeapAllocator>::ConstructDefaultItems(
    unsigned aiStartIndex, unsigned aiCount) {
    VatsEffectTarget::GeometrySegmentState* next = static_cast<VatsEffectTarget::GeometrySegmentState*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) VatsEffectTarget::GeometrySegmentState;
}
}   // namespace ns_BSTArray_ConstructDefaultItems_VatsEffectTarget

// @f4 0x1401ed020  bscore/BSTArray.h:847
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_Deallocate {
class PinnedArrayAllocator;
void BSTSmallArrayHeapAllocatorCore_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_Deallocate()
{
    BSTSmallArrayHeapAllocatorCore_Deallocate(allocator);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_Deallocate

// @f4 0x1401ed030  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_uint_BSFixedString {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_uint_BSFixedString(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_uint_BSFixedString

// @f4 0x1401ed100  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_GeometrySegmentState {


class BSFixedString;
extern void BSFixedString_dtor(BSFixedString*) throw();
class BSFixedString {
    const char* entry;
public:
    ~BSFixedString() { BSFixedString_dtor(this); }
};

class SegmentMap;
extern void BSTScatterTableBase_dtor_uint_BSFixedString(SegmentMap*) throw();
class SegmentMap {
    unsigned char tableState[40];
public:
    ~SegmentMap() { BSTScatterTableBase_dtor_uint_BSFixedString(this); }
};

struct NamedSegment {
    unsigned char state[8];
    SegmentMap segment;
    BSFixedString name;
};

class VatsEffectTarget {
public:
    struct GeometrySegmentState {
        NiPointer<NiRefObject> geometry;
        NamedSegment segment;
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x1401ed100
void BSTArray<VatsEffectTarget::GeometrySegmentState, BSTArrayHeapAllocator>::DestructItems(
    unsigned aiStartIndex, unsigned aiCount) {
    VatsEffectTarget::GeometrySegmentState* next = static_cast<VatsEffectTarget::GeometrySegmentState*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~GeometrySegmentState();
}
}   // namespace ns_BSTArray_DestructItems_GeometrySegmentState

// @f4 0x1401ed170  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSTSmartPointer_VatsEffectTarget {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// A reference-counted object whose class is not identified yet; the count is its first field.
struct Unknown_Object {
    long refCount;
};

void VatsEffectTarget_dtor(Unknown_Object* object);

// A buffer of references to Unknown_Object.
struct Unknown_Buffer {
    Unknown_Object** entries;
};

void BSTArray_DestructItems_VatsEffectTarget(Unknown_Buffer* buffer, uint32_t aiStartIndex, uint32_t aiCount)
{
    Unknown_Object** entry = buffer->entries + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i, ++entry) {
        Unknown_Object* object = *entry;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            VatsEffectTarget_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(object, false);
        }
    }
}
}   // namespace ns_BSTArray_DestructItems_BSTSmartPointer_VatsEffectTarget

// @f4 0x1401ed1f0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSGeometrySegmentData {
class NiRefObject { public: virtual ~NiRefObject(); virtual void DeleteThis(); volatile long refCount; };
struct RefPtrArray { void* owner; NiRefObject** data; void ReleaseRange(uint32_t index, uint32_t count); };
void RefPtrArray::ReleaseRange(uint32_t aiStartIndex, uint32_t aiCount) { NiRefObject** p = data + aiStartIndex; for (uint32_t i = 0; i < aiCount; i++) { NiRefObject* o = p[i]; if (o && _InterlockedDecrement(&o->refCount) == 0) o->DeleteThis(); } }
}   // namespace ns_BSTArray_DestructItems_BSGeometrySegmentData

// @f4 0x1401ed240  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_NiAVObject {
// BSTArray_DestructItems_NiAVObject: releases a_count reference-counted entries of a small-buffer array, starting
// at a_index. Bit 31 of the header says the entries are stored inline instead of on the heap.

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;
};

struct SmallRefArray
{
    unsigned int header;
    union
    {
        NiRefObject* inlineEntries[1];
        NiRefObject** heapEntries;
    };
};

void BSTArray_DestructItems_NiAVObject(SmallRefArray* a_array, unsigned int aiStartIndex, unsigned int aiCount)
{
    NiRefObject** entries = (a_array->header & 0x80000000) ? a_array->inlineEntries : a_array->heapEntries;
    NiRefObject** entry = entries + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        NiRefObject* object = entry[i];
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_BSTArray_DestructItems_NiAVObject

// @f4 0x1401ed2c0  gamebryo/corelibs/nimain/BSGeometrySegmentData.h:67
extern unsigned char BSGeometrySegmentFlagData_SegmentBoneDisabledC[];

void operator_ne_BSFixedString_char(void*, void*);
void* BSGeometrySegmentFlagData_GetSegmentBoneName();

void BSGeometrySegmentFlagData_GetEnabled()
{
    operator_ne_BSFixedString_char(BSGeometrySegmentFlagData_SegmentBoneDisabledC, BSGeometrySegmentFlagData_GetSegmentBoneName());
}

// @f4 0x1401ed300  shared/misc/VatsEffectControl.h:63
namespace ns_VatsEffectTarget_HighlightPart_VatsEffectControl {
struct VatsEffectTarget;

struct BSGeometrySegmentFlagData
{
	char data[0x68];
};

struct VatsEffectTarget
{
	char pad00[0x38];
	BSGeometrySegmentFlagData Parts;
	unsigned char bPartiallyLit;
    void HighlightPart(unsigned int auiArg1, unsigned int auiArg2);
};

extern char BSGeometrySegmentFlagData_SegmentBoneDisabledC[];
extern char BSGeometrySegmentFlagData_SegmentBoneDefaultC[];
void BSGeometrySegmentFlagData_SetAllSegmentBoneNames(void*, void*);
unsigned __int64 BSGeometrySegmentFlagData_SetSegmentBoneName(void*, unsigned int, void*);

void VatsEffectTarget::HighlightPart(unsigned int auiPart, unsigned int auiSubSegmentIndex)
{
	if (!bPartiallyLit)
	{
	BSGeometrySegmentFlagData_SetAllSegmentBoneNames(&Parts, BSGeometrySegmentFlagData_SegmentBoneDisabledC);
	}
	unsigned __int64 setSegmentBoneName = BSGeometrySegmentFlagData_SetSegmentBoneName(&Parts, (((unsigned char)((unsigned int)auiPart) << 8) | (unsigned char)((unsigned int)auiSubSegmentIndex)) << 8, BSGeometrySegmentFlagData_SegmentBoneDefaultC);
	unsigned __int64 v0 = setSegmentBoneName;
	bPartiallyLit = 1;
}
}   // namespace ns_VatsEffectTarget_HighlightPart_VatsEffectControl

// @f4 0x1401ed370  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_BSGeometrySegmentData {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve_BSGeometrySegmentData(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_InitialReserve_BSGeometrySegmentData(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_InitialReserve_BSGeometrySegmentData

// @f4 0x1401ed3b0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_VatsEffectTarget {
struct BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_MoveItems_VatsEffectTarget

// @f4 0x1401ed3e0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_uint_BSFixedString {
void BSTScatterTableKernel_NoOpFunctor_uint_BSFixedString()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_uint_BSFixedString

// @f4 0x1401ed3f0  bscore/BSTArray.inl:367
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[8];
    int value;
};

// Reads the value through argument 1.
int BSTArray_QAllocSize_VatsEffectTarget(Owner* p) { return p->value; }

// @f4 0x1401ed400  bscore/BSTSmallArray.inl:28
unsigned int BSTSmallArrayHeapAllocator_32_QAllocSize(const unsigned int* value)
{
    return *value & 0x7fffffff;
}

// @f4 0x1401ed410  bsshader/BSShaderAccumulator.h:238
namespace ns_BSShaderAccumulator_QBatchRenderer {
    struct BSShaderAccumulator { char m_pad[1];
    BSShaderAccumulator* QBatchRenderer();
};
BSShaderAccumulator* BSShaderAccumulator::QBatchRenderer() { return (BSShaderAccumulator*)(this + 0xc8); }
}   // namespace ns_BSShaderAccumulator_QBatchRenderer

// @f4 0x1401ed420  shared/misc/OldScreenEffectControl.h:27
namespace ns_OldScreenEffectControl_QBrightness {
// OldScreenEffectControl_QBrightness: float getter at offset 0xc.
// src: reasoned â€” movss getter shape.
struct OldScreenEffectControl {
    void* UVOffset;
    int fBurstAmount;
    float fBrightness;
    float QBrightness();
};
float OldScreenEffectControl::QBrightness() { return fBrightness; }
}   // namespace ns_OldScreenEffectControl_QBrightness

// @f4 0x1401ed430  bscore/BSTSmallArray.inl:68
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    uint32_t f00;           // +0x00 flag word (0x80000000 = embedded form)
    uint32_t unk04;         // +0x04 (Q4 debt)
    void* f08;              // +0x08 embedded base or pointer

    void* BSTSmallArrayHeapAllocator_32_QBuffer();
};

void* Cls::BSTSmallArrayHeapAllocator_32_QBuffer()
{
    if (f00 & 0x80000000u) {
        return &f08;
    }
    return f08;
}

// @f4 0x1401ed450  shared/misc/OldScreenEffectControl.h:26
namespace ns_OldScreenEffectControl_QBurstAmount {
// OldScreenEffectControl_QBurstAmount: float getter at offset 8.
// src: reasoned â€” movss getter shape.
struct OldScreenEffectControl {
    void* UVOffset;
    float fBurstAmount;
    float QBurstAmount();
};
float OldScreenEffectControl::QBurstAmount() { return fBurstAmount; }
}   // namespace ns_OldScreenEffectControl_QBurstAmount

// @f4 0x1401ed460  shared/misc/VatsEffectControl.h:78
namespace ns_VatsEffectTarget_QEnabledParts {
struct VatsEffectTarget {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t Objects_ExtendedBuffer_Core_Buffer;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t unk38;
    void* QEnabledParts();
};

void* VatsEffectTarget::QEnabledParts() {
    return &unk38;
}
}   // namespace ns_VatsEffectTarget_QEnabledParts

// @f4 0x1401ed470  shared/misc/VatsEffectControl.h:88
struct VatsEffectTarget
{
    uint8_t unknown000[0x88];
    uint64_t unknown088;
    uint64_t unknown090;
    bool QHasOcclusionQueries();
};

bool VatsEffectTarget::QHasOcclusionQueries()
{
    if (unknown088 == 0 && unknown090 == 0)
        return false;
    return true;
}

// @f4 0x1401ed490  bscore/BSTScatterTable.h:1615
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_unsigned_int_BSFixedString_QKey(void* self) { return self; }

// @f4 0x1401ed4a0  bscore/BSTScatterTable.h:77
// Returns the object itself.
void* BSTScatterTableEntry_QKey_uint_BSFixedString(void* self) { return self; }

// @f4 0x1401ed4b0  gamebryo/corelibs/nimain/BSGeometrySegmentData.h:291
uint32_t BSGeometrySegmentData_QNumDraws(uint64_t self)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(self + 0x3d);
    if (value1 == 0) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(self + 0x28);
        return value2;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(self + 0x34);
    if (value2 > 0) {
        return 1;
    }
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(self + 0x28);
    return value3;
}

// @f4 0x1401ed4d0  shared/misc/VatsEffectControl.h:79
namespace ns_VatsEffectTarget_QObjects {
struct VatsEffectTarget {
    uint64_t unk00;
    uint8_t unk08;
    void* QObjects();
};

void* VatsEffectTarget::QObjects() {
    return &unk08;
}
}   // namespace ns_VatsEffectTarget_QObjects

// @f4 0x1401ed4e0  shared/misc/VatsEffectControl.h:89
unsigned __int64 VatsEffectTarget_QOcclusionQuery(const unsigned __int64* values, int index)
{
    return values[static_cast<__int64>(index) + 17];
}

// @f4 0x1401ed4f0  shared/misc/VatsEffectControl.h:74
namespace ns_VatsEffectTarget_QPartLit {
extern char BSGeometrySegmentFlagData_SegmentBoneDisabledC[];
unsigned __int64 BSGeometrySegmentFlagData_GetSegmentBoneName(unsigned __int64, unsigned int);
void operator_ne_BSFixedString_char(void*, unsigned __int64);

void VatsEffectTarget_QPartLit(unsigned __int64 auiArg0, unsigned char auiPart)
{
	unsigned __int64 segmentBoneName = BSGeometrySegmentFlagData_GetSegmentBoneName(auiArg0 + 0x38, ((unsigned char)auiPart << 0x10) | 0xff00);
	operator_ne_BSFixedString_char(BSGeometrySegmentFlagData_SegmentBoneDisabledC, segmentBoneName);
}
}   // namespace ns_VatsEffectTarget_QPartLit

// @f4 0x1401ed5f0  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_VatsEffectTarget_Release {
class MemoryManager;

struct VatsEffectTarget {
    volatile long referenceCount;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void VatsEffectTarget_dtor(VatsEffectTarget* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage(VatsEffectTarget* apPtr)
{
    if (apPtr && _InterlockedDecrement(&apPtr->referenceCount) == 0) {
        VatsEffectTarget_dtor(apPtr);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apPtr, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_VatsEffectTarget_Release

// @f4 0x1401ed660  bscore/BSTArray.inl:1040
namespace ns_BSTArray_Remove_VatsEffectTarget {
class MemoryManager {
public:
    static MemoryManager* GetSingleton();
    void Deallocate(void* a_mem, bool a_alignment);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* a_mgr, uint32_t* a_state);

inline MemoryManager* MemoryManager::GetSingleton() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

class VatsEffectTarget;
void VatsEffectTarget_dtor(VatsEffectTarget* a_target);

class VatsEffectTarget {
public:
    long refCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* a_ptr) {
        if (_InterlockedDecrement(&a_ptr->refCount) == 0) {
            VatsEffectTarget_dtor(a_ptr);
            MemoryManager::GetSingleton()->Deallocate(a_ptr, false);
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() {
        if (ptr) {
            RefManager<T>::Release(ptr);
        }
    }

    T* ptr;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void BSTArray_DestructItems_VatsEffectTarget(uint32_t a_index, uint32_t a_count);
    void RemoveRange(uint32_t a_index, uint32_t a_count);
};

// src: reasoned
template <class T, class Allocator>
void BSTArray<T, Allocator>::RemoveRange(uint32_t aiIndex, uint32_t aiHowMany) {
    if (aiHowMany == size) {
        if (data) {
            uint32_t count = size;
            T* it = static_cast<T*>(data);
            for (uint32_t i = 0; i < count; ++i) {
                it[i].~T();
            }
            size = 0;
        }
    } else {
        BSTArray_DestructItems_VatsEffectTarget(aiIndex, aiHowMany);
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(T));
        size -= aiHowMany;
    }
}

template void BSTArray<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveRange(uint32_t, uint32_t);
}   // namespace ns_BSTArray_Remove_VatsEffectTarget

// @f4 0x1401ed740  bscore/BSTArray.inl:1076
namespace ns_BSTArray_RemoveAt_VatsEffectTarget {
// addr: 0x140fdee10
// src: reasoned from PC_PDB_2019 0x140fdee10 (BSTArray<BSPointerHandleSmartPointer<Projectile handle>,BSTArrayHeapAllocator>::RemoveFast)

struct Item
{
    uint64_t ptr;
};

class Iterator
{
public:
    Iterator() : pItem(0) {}
    Iterator(Item* apItem) : pItem(apItem) {}
    Iterator(const Iterator& arOther) : pItem(arOther.pItem) {}

    Item* pItem;
};

class Array
{
public:
    bool empty() const { return uiSize == 0; }

    unsigned int IndexOf(Iterator aWhere)
    {
        return static_cast<unsigned int>(aWhere.pItem - pData);
    }

    Iterator At(unsigned int auiIndex)
    {
        if (empty())
            return Iterator();
        return Iterator(pData + auiIndex);
    }

    void BSTArray_Remove_VatsEffectTarget(unsigned int auiIndex, unsigned int auiHowMany);
    Iterator BSTArray_RemoveAt_VatsEffectTarget(Iterator aWhere);

    Item* pData;   // 00
    uint32_t uiCapacity;     // 08
    uint32_t uiPad;          // 0c
    uint32_t uiSize;         // 10
};

Iterator Array::BSTArray_RemoveAt_VatsEffectTarget(Iterator aWhere)
{
    unsigned int uiIndex = IndexOf(aWhere);
    BSTArray_Remove_VatsEffectTarget(uiIndex, 1);
    return At(uiIndex);
}
}   // namespace ns_BSTArray_RemoveAt_VatsEffectTarget

// @f4 0x1401ed7b0  bscore/BSTArray.inl:1121
namespace ns_BSTArray_RemoveFast_BSTSmartPointer_VatsEffectTarget {
// addr: 0x140fdee10
// src: reasoned from PC_PDB_2019 0x140fdee10 (BSTArray<BSPointerHandleSmartPointer<Projectile handle>,BSTArrayHeapAllocator>::RemoveFast)

struct Item
{
    uint64_t ptr;
};

class Iterator
{
public:
    Iterator() : pItem(0) {}
    Iterator(Item* apItem) : pItem(apItem) {}
    Iterator(const Iterator& arOther) : pItem(arOther.pItem) {}

    Item* pItem;
};

class Array
{
public:
    bool empty() const { return uiSize == 0; }

    unsigned int IndexOf(Iterator aWhere)
    {
        return static_cast<unsigned int>(aWhere.pItem - pData);
    }

    Iterator At(unsigned int auiIndex)
    {
        if (empty())
            return Iterator();
        return Iterator(pData + auiIndex);
    }

    void BSTArray_RemoveFast_BSTSmartPointer_VatsEffectTarget(unsigned int auiIndex, unsigned int auiHowMany);
    Iterator BSTArray_RemoveFast_VatsEffectTarget_BSTArrayIterator(Iterator aWhere);

    Item* pData;   // 00
    uint32_t uiCapacity;     // 08
    uint32_t uiPad;          // 0c
    uint32_t uiSize;         // 10
};

Iterator Array::BSTArray_RemoveFast_VatsEffectTarget_BSTArrayIterator(Iterator aWhere)
{
    unsigned int uiIndex = IndexOf(aWhere);
    BSTArray_RemoveFast_BSTSmartPointer_VatsEffectTarget(uiIndex, 1);
    return At(uiIndex);
}
}   // namespace ns_BSTArray_RemoveFast_BSTSmartPointer_VatsEffectTarget

// @f4 0x1401ed820  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTSmartPointer_VatsEffectTarget_BSTSmartPointerIntrusiveRefCount_uint {
struct Arr {
    void* data;
    uint8_t unknown8[8];
    BSTArrayBase base;
};

void BSTArray_DestructItems_VatsEffectTarget(Arr* arr);

// Erases len items at start, compacting the tail with MoveItems.
void BSTArray_RemoveFast_BSTSmartPointer_VatsEffectTarget(Arr* arr, uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = arr->base.size - aiIndex - aiHowMany;
    uint32_t n = aiHowMany;
    if (remaining < aiHowMany)
        n = remaining;
    BSTArray_DestructItems_VatsEffectTarget(arr);
    arr->base.MoveItems(arr->data, aiIndex, arr->base.size - n, n, 8);
    arr->base.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSTSmartPointer_VatsEffectTarget_BSTSmartPointerIntrusiveRefCount_uint

// @f4 0x1401ed8b0  gamebryo/corelibs/nimain/BSGeometrySegmentData.h:56
namespace ns_BSGeometrySegmentFlagData_SetAllSegmentBoneNames {
class BSFixedString
{
public:
    ~BSFixedString() throw();
    BSFixedString& operator=(const BSFixedString& other) throw();
    const char* pData;
};

template <class K> struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class S, class H, class A, int N> struct BSTScatterTableTraits;

typedef BSTScatterTableEntry<uint32_t, BSFixedString, BSTScatterTableDefaultKVStorage> SegmentEntryT;
typedef BSTScatterTableTraits<uint32_t, BSFixedString, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<uint32_t>, BSTScatterTableHeapAllocator<SegmentEntryT>, 8> SegmentTraits;

template <class Traits>
struct BSTScatterTableKernel
{
    static void NoOpFunctor(const uint32_t& key, const BSFixedString& value) throw();
};

struct SegmentEntry
{
    uint32_t key;
    BSFixedString value;
    SegmentEntry* next;
};

class BSGeometrySegmentFlagData
{
public:
    void SetAllSegmentBoneNames(const BSFixedString& arBoneName);

    char pad00[0xc];
    uint32_t count;             // 0x0c
    uint32_t freeIndex;         // 0x10
    uint32_t freeCount;         // 0x14
    char pad18[0x10];
    SegmentEntry* entries;      // 0x28
    BSFixedString BaseBoneName; // 0x30
};

// src: PC_PDB_2019 0x1401ed8b0
void BSGeometrySegmentFlagData::SetAllSegmentBoneNames(const BSFixedString& arBoneName)
{
    BaseBoneName = arBoneName;
    SegmentEntry* e = entries;
    if (e)
    {
        uint32_t n = count;
        if (n)
        {
            do
            {
                --n;
                if (e->next)
                {
                    BSTScatterTableKernel<SegmentTraits>::NoOpFunctor(e->key, e->value);
                    e->next = 0;
                    e->value.~BSFixedString();
                }
                ++e;
            } while (n);
        }
    }
    else
        count = 0;
    freeIndex = count;
    freeCount = count;
}
}   // namespace ns_BSGeometrySegmentFlagData_SetAllSegmentBoneNames

// @f4 0x1401ed950  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_GeometrySegmentState {
struct VatsEffectTarget_GeometrySegmentState;  // VatsEffectTarget::GeometrySegmentState
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<VatsEffectTarget::GeometrySegmentState, BSTArrayHeapAllocator>
struct VatsEffectTarget_GeometrySegmentStateArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void VatsEffectTarget_GeometrySegmentStateArray::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, 64  /* sizeof(VatsEffectTarget::GeometrySegmentState) */);
}
}   // namespace ns_BSTArray_SetAllocSize_GeometrySegmentState

// @f4 0x1401ed990  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_BSTSmartPointer_VatsEffectTarget {
struct BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountArray::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, 8  /* sizeof(BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_SetAllocSize_BSTSmartPointer_VatsEffectTarget

// @f4 0x1401eda80  shared/misc/VatsEffectControl.h:72
namespace ns_VatsEffectTarget_UnhighlightAll {
struct VatsEffectTarget;

struct BSGeometrySegmentFlagData
{
	char data[0x68];
};

struct VatsEffectTarget
{
	char pad00[0x38];
	BSGeometrySegmentFlagData Parts;
	unsigned char bPartiallyLit;
    void UnhighlightAll();
};

extern char BSGeometrySegmentFlagData_SegmentBoneDisabledC[];
unsigned __int64 BSGeometrySegmentFlagData_SetAllSegmentBoneNames(void*, void*);

void VatsEffectTarget::UnhighlightAll()
{
	unsigned __int64 setAllSegmentBoneNames = BSGeometrySegmentFlagData_SetAllSegmentBoneNames(&Parts, BSGeometrySegmentFlagData_SegmentBoneDisabledC);
	unsigned __int64 v0 = setAllSegmentBoneNames;
	bPartiallyLit = 0;
}
}   // namespace ns_VatsEffectTarget_UnhighlightAll

// @f4 0x1429b8c10  shared/misc/VatsEffectControl.cpp:32
namespace ns_init_VatsEffectControl_EffectOccluders {
extern unsigned char VatsEffectControl_EffectOccluders[];
extern unsigned char VatsEffectControl_EffectOccluders_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_VatsEffectControl_EffectOccluders();

void init_VatsEffectControl_EffectOccluders()
{
    BSTArrayHeapAllocator_ctor(VatsEffectControl_EffectOccluders);
    BSTArrayBase_ctor(VatsEffectControl_EffectOccluders_iSize);
    atexit_atonexit(atexit_VatsEffectControl_EffectOccluders);
}
}   // namespace ns_init_VatsEffectControl_EffectOccluders

// @f4 0x1429b8c40  shared/misc/VatsEffectControl.cpp:30
namespace ns_init_VatsEffectControl_OcclusionQueryTargets {
extern unsigned char VatsEffectControl_OcclusionQueryTargets[];
extern unsigned char VatsEffectControl_OcclusionQueryTargets_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_VatsEffectControl_OcclusionQueryTargets();

void init_VatsEffectControl_OcclusionQueryTargets()
{
    BSTArrayHeapAllocator_ctor(VatsEffectControl_OcclusionQueryTargets);
    BSTArrayBase_ctor(VatsEffectControl_OcclusionQueryTargets_iSize);
    atexit_atonexit(atexit_VatsEffectControl_OcclusionQueryTargets);
}
}   // namespace ns_init_VatsEffectControl_OcclusionQueryTargets

// @f4 0x1429b8c70  shared/misc/VatsEffectControl.cpp:31
namespace ns_init_VatsEffectControl_RenderedOcclusionTargets {
extern unsigned char VatsEffectControl_RenderedOcclusionTargets[];
extern unsigned char VatsEffectControl_RenderedOcclusionTargets_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_VatsEffectControl_RenderedOcclusionTargets();

void init_VatsEffectControl_RenderedOcclusionTargets()
{
    BSTArrayHeapAllocator_ctor(VatsEffectControl_RenderedOcclusionTargets);
    BSTArrayBase_ctor(VatsEffectControl_RenderedOcclusionTargets_iSize);
    atexit_atonexit(atexit_VatsEffectControl_RenderedOcclusionTargets);
}
}   // namespace ns_init_VatsEffectControl_RenderedOcclusionTargets

// @f4 0x1429b8ca0  shared/misc/VatsEffectControl.cpp:39
namespace ns_init_VatsEffectControl_ScreenEffects {
extern uint8_t VatsEffectControl_ScreenEffects;
void* OldScreenEffectControl_ctor(void*);

void* init_VatsEffectControl_ScreenEffects(void) {
    return OldScreenEffectControl_ctor(&VatsEffectControl_ScreenEffects);
}
}   // namespace ns_init_VatsEffectControl_ScreenEffects

// @f4 0x1429b8cb0  shared/misc/VatsEffectControl.cpp:29
namespace ns_init_VatsEffectControl_Targets {
extern unsigned char VatsEffectControl_Targets[];
extern unsigned char VatsEffectControl_Targets_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_VatsEffectControl_Targets();

void init_VatsEffectControl_Targets()
{
    BSTArrayHeapAllocator_ctor(VatsEffectControl_Targets);
    BSTArrayBase_ctor(VatsEffectControl_Targets_iSize);
    atexit_atonexit(atexit_VatsEffectControl_Targets);
}
}   // namespace ns_init_VatsEffectControl_Targets

// @f4 0x1429b8ce0  shared/misc/VatsEffectControl.cpp:62
namespace ns_init_TargetArrayLock {
extern int TargetArrayLock_uiLockCount;

void init_TargetArrayLock()
{
    TargetArrayLock_uiLockCount = 0;
}
}   // namespace ns_init_TargetArrayLock

// @f4 0x1429b92a0  shared/misc/VatsEffectControl.cpp:61
namespace ns_init_spAccumulator {
extern uint8_t atexit_spAccumulator;
void* atexit_atonexit(void*);

void* init_spAccumulator(void) {
    return atexit_atonexit(&atexit_spAccumulator);
}
}   // namespace ns_init_spAccumulator

// @f4 0x1429b92b0  shared/misc/VatsEffectControl.cpp:60
namespace ns_init_spCustomCamera {
extern uint8_t atexit_spCustomCamera;
void* atexit_atonexit(void*);

void* init_spCustomCamera(void) {
    return atexit_atonexit(&atexit_spCustomCamera);
}
}   // namespace ns_init_spCustomCamera

// @f4 0x1429b92c0  shared/misc/VatsEffectControl.cpp:56
class BSFixedString;

extern BSFixedString strLimbNodeName;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_strLimbNodeName();
extern int atexit_atonexit(void (*cleanup)());

void init_strLimbNodeName()
{
    BSFixedString_ctor_char(&strLimbNodeName, "Severed Limbs");
    atexit_atonexit(atexit_strLimbNodeName);
}

// @f4 0x142b5e2c0
namespace ns_atexit_VatsEffectControl_EffectOccluders {
struct Object;
struct NiRefObject;

struct Object
{
    NiRefObject* m0; // +0x0
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int VatsEffectControl_EffectOccluders_iSize;
extern void* VatsEffectControl_EffectOccluders;
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

void atexit_VatsEffectControl_EffectOccluders()
{
    Object* value7 = (Object*)VatsEffectControl_EffectOccluders;
    if (VatsEffectControl_EffectOccluders != 0)
    {
        Object* value6 = (Object*)VatsEffectControl_EffectOccluders;
        if (VatsEffectControl_EffectOccluders_iSize != 0)
        {
            void* value = VatsEffectControl_EffectOccluders;
            int value2 = VatsEffectControl_EffectOccluders_iSize;
            Object* cur = (Object*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    NiRefObject* value5 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m_uiRefCount);
                    if (count0 == 0)
                    {
                        value5->DeleteThis();
                    }
                }
                cur = (Object*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(&VatsEffectControl_EffectOccluders);
        VatsEffectControl_EffectOccluders_iSize = 0;
        value7 = value6;
    }
    BSTArrayBase_dtor(&VatsEffectControl_EffectOccluders_iSize);
    BSTArrayHeapAllocator_dtor(&VatsEffectControl_EffectOccluders);
}
}   // namespace ns_atexit_VatsEffectControl_EffectOccluders

// @f4 0x142b5e340
namespace ns_atexit_VatsEffectControl_OcclusionQueryTargets {
// The destructor of a static array of counted object pointers, written out as the function the compiler generates,
// because the checker binds only placeholders.
// atexit_VatsEffectControl_OcclusionQueryTargets: each pointer lets go of its object (an object whose last reference goes is destroyed by VatsEffectTarget_dtor
// and its memory returned to the heap), then the array's block goes back to its allocator and the size becomes 0. The
// array uses include/ BSTArray.h; its base destructors (0x141b10fc0, 0x141b11250 in BSTArray.h's list) are called as
// placeholders; the pointer and the object are private stand-ins (the count at +0); MemoryManager::Deallocate is
// bound by name.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

struct CountedObject
{
    long refCount;
};

void VatsEffectTarget_dtor(CountedObject* object);   // the object's destructor

class CountedPointer
{
public:
    ~CountedPointer()
    {
        CountedObject* object = _ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
        {
            VatsEffectTarget_dtor(object);
            GetMemoryManager().Deallocate(object, false);
        }
    }

    CountedObject* _ptr;
};

void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator's destructor

struct CountedPointerArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern CountedPointerArray VatsEffectControl_OcclusionQueryTargets;

void atexit_VatsEffectControl_OcclusionQueryTargets()
{
    CountedPointerArray& array = VatsEffectControl_OcclusionQueryTargets;
    if (array.allocator.data)
    {
        CountedPointer* elements = static_cast<CountedPointer*>(array.allocator.data);
        uint32_t size = array.base.size;
        for (uint32_t i = 0; i < size; ++i)
            elements[i].~CountedPointer();
        array.allocator.Deallocate();
        array.base.size = 0;
    }
    BSTArrayBase_dtor(&array.base);
    BSTArrayHeapAllocator_dtor(&array.allocator);
}
}   // namespace ns_atexit_VatsEffectControl_OcclusionQueryTargets

// @f4 0x142b5e400
namespace ns_atexit_VatsEffectControl_RenderedOcclusionTargets {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};


extern int MemoryManager_Instance_uiinitFence;
extern int VatsEffectControl_RenderedOcclusionTargets_iSize;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* VatsEffectControl_RenderedOcclusionTargets;
void* VatsEffectTarget_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

void atexit_VatsEffectControl_RenderedOcclusionTargets()
{
    Object* value12 = (Object*)VatsEffectControl_RenderedOcclusionTargets;
    if (VatsEffectControl_RenderedOcclusionTargets != 0)
    {
        Object* value10 = (Object*)VatsEffectControl_RenderedOcclusionTargets;
        if (VatsEffectControl_RenderedOcclusionTargets_iSize != 0)
        {
            void* value = VatsEffectControl_RenderedOcclusionTargets;
            int value2 = VatsEffectControl_RenderedOcclusionTargets_iSize;
            Object* cur = (Object*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            void* value9;
            do
            {
                value9 = cur->m0;
                if (cur->m0 != 0)
                {
                    void* value5 = cur->m0;
                    if (_InterlockedDecrement((long*)&cur->m0->m0) == 0)
                    {
                        VatsEffectTarget_dtor(value5);
                        if (MemoryManager_Instance_uiinitFence != 2)
                        {
                            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        }
                        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value5, 0);
                    }
                    value9 = value5;
                }
                cur = (Object*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value10 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(&VatsEffectControl_RenderedOcclusionTargets);
        VatsEffectControl_RenderedOcclusionTargets_iSize = 0;
        value12 = value10;
    }
    BSTArrayBase_dtor(&VatsEffectControl_RenderedOcclusionTargets_iSize);
    BSTArrayHeapAllocator_dtor(&VatsEffectControl_RenderedOcclusionTargets);
}
}   // namespace ns_atexit_VatsEffectControl_RenderedOcclusionTargets

// @f4 0x142b5e4c0
namespace ns_atexit_VatsEffectControl_Targets {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};


extern int MemoryManager_Instance_uiinitFence;
extern int VatsEffectControl_Targets_iSize;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* VatsEffectControl_Targets;
void* VatsEffectTarget_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

void atexit_VatsEffectControl_Targets()
{
    Object* value12 = (Object*)VatsEffectControl_Targets;
    if (VatsEffectControl_Targets != 0)
    {
        Object* value10 = (Object*)VatsEffectControl_Targets;
        if (VatsEffectControl_Targets_iSize != 0)
        {
            void* value = VatsEffectControl_Targets;
            int value2 = VatsEffectControl_Targets_iSize;
            Object* cur = (Object*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            void* value9;
            do
            {
                value9 = cur->m0;
                if (cur->m0 != 0)
                {
                    void* value5 = cur->m0;
                    if (_InterlockedDecrement((long*)&cur->m0->m0) == 0)
                    {
                        VatsEffectTarget_dtor(value5);
                        if (MemoryManager_Instance_uiinitFence != 2)
                        {
                            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        }
                        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value5, 0);
                    }
                    value9 = value5;
                }
                cur = (Object*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value10 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(&VatsEffectControl_Targets);
        VatsEffectControl_Targets_iSize = 0;
        value12 = value10;
    }
    BSTArrayBase_dtor(&VatsEffectControl_Targets_iSize);
    BSTArrayHeapAllocator_dtor(&VatsEffectControl_Targets);
}
}   // namespace ns_atexit_VatsEffectControl_Targets

// @f4 0x142b5e8c0
namespace ns_atexit_spAccumulator {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern NiRefObject* spAccumulator;

void atexit_spAccumulator()
{
    NiRefObject* object = spAccumulator;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_spAccumulator

// @f4 0x142b5e8e0
namespace ns_atexit_spCustomCamera {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern NiRefObject* spCustomCamera;

void atexit_spCustomCamera()
{
    NiRefObject* object = spCustomCamera;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_spCustomCamera

// @f4 0x142b5e900
namespace ns_atexit_strLimbNodeName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strLimbNodeName;
void BSFixedString_dtor(void *object);

void atexit_strLimbNodeName() { BSFixedString_dtor(&strLimbNodeName); }
}   // namespace ns_atexit_strLimbNodeName

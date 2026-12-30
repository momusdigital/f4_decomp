// Functions of shared/ai/BGSProcedureRange in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include <stdint.h>
#include "shared/Point3.h"
#include "havok_base.h"
#include "hkcdRay.h"
#include "Setting.h"

// @f4 0x140027200  Havok/physics/physics/collide/query/collector/hknpClosestHitCollector.inl:38
class hknpCollisionResult;
class hknpClosestHitCollector { public: unsigned __int64 prefix[3]; unsigned char hitStorage[1]; virtual const hknpCollisionResult* getHits() const; };
// src: PC_PDB_2019 0x140027200
const hknpCollisionResult* hknpClosestHitCollector::getHits() const {
 return reinterpret_cast<const hknpCollisionResult*>(hitStorage);
}

// @f4 0x140027210  Havok/common/base/memory/router/hkMemoryRouter.h:150
namespace ns_hkMemoryRouter_getInstance {
// src: PC_PDB_2019 0x140027210

extern unsigned long hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
};

hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
}
}   // namespace ns_hkMemoryRouter_getInstance

// @f4 0x140027220  Havok/common/base/object/HkReferencedObject.inl:30
namespace ns_hkReferencedObject_getMemorySizeAndFlags {

class hkReferencedObject : public hkBaseObject {
public:
    // src: PC_PDB_2019 0x140027220
    int getMemorySizeAndFlags() const;

private:
    unsigned int m_memSizeAndRefCount;
    unsigned int unk0c;
};

int hkReferencedObject::getMemorySizeAndFlags() const {
    return static_cast<int>(m_memSizeAndRefCount >> 16);
}
}   // namespace ns_hkReferencedObject_getMemorySizeAndFlags

// @f4 0x140027230  Havok/physics/physics/collide/query/collector/hknpClosestHitCollector.inl:33
namespace ns_hknpClosestHitCollector_getNumHits {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hknpClosestHitCollector
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void reset();
    virtual void addHit();
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const void* getHits() const;
};

int hknpClosestHitCollector_getNumHits(const hknpClosestHitCollector* object)
{
    return object->hasHit() == true;
}
}   // namespace ns_hknpClosestHitCollector_getNumHits

// @f4 0x140027260  Havok/physics/physics/collide/query/collector/hknpClosestHitCollector.inl:28
namespace ns_hknpClosestHitCollector_hasHit {
struct hknpClosestHitCollector;

struct hknpClosestHitCollector
{
    uint8_t pad0[0x80];
    unsigned char m_hasHit; // +0x80
};


bool hknpClosestHitCollector_hasHit(const hknpClosestHitCollector* apArg1)
{
    return (apArg1->m_hasHit != 0);
}
}   // namespace ns_hknpClosestHitCollector_hasHit

// @f4 0x140027270  Havok/common/base/memory/router/hkMemoryRouter.h:96
namespace ns_hkMemoryRouter_heap {


class hkMemoryRouter {
public:
    hkLifoAllocator m_stack;             // 0x00, 80 bytes
    hkMemoryAllocator* m_temp;           // 0x50
    hkMemoryAllocator* m_heap;           // 0x58
    hkMemoryAllocator* m_debug;          // 0x60
    hkMemoryAllocator* m_solver;         // 0x68
    void* m_userData;                    // 0x70
    unsigned int m_refObjLocalStore;     // 0x78
    hkMemoryAllocator& heap();
};

// src: PC_PDB_2019 0x140027270
hkMemoryAllocator& hkMemoryRouter::heap() {
    return *m_heap;
}
}   // namespace ns_hkMemoryRouter_heap

// @f4 0x140027280  Havok/geometry/internal/types/hkcdRay.inl:11
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdRay_setDirection {
#define HK_DISABLE_MATH_CONSTRUCTORS


// src: PC_PDB_2019 0x140027280
void hkcdRay_setDirection(const hkVector4f& direction, const hkSimdFloat32& fraction, hkcdRay* __restrict ray)
{
    hkVector4f packedDirection;
    packedDirection.setXYZ_W(direction, fraction);
    packedDirection.zeroIfTrue(packedDirection.equalZero());
    hkVector4f invDirection;
    invDirection.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(packedDirection);
    invDirection.setInt24W(packedDirection.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
    // Q14: Keep the direction local until both ray fields are ready to store.
    ray->m_direction = packedDirection;
    ray->m_invDirection = invDirection;
}
}   // namespace ns_hkcdRay_setDirection
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x140027330  bscore/newoverloads.h:140
namespace ns_ourFree {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void ourFree_BGSProcedureRange(void* apPtr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apPtr, 0);
}
}   // namespace ns_ourFree

// @f4 0x140027370  bscore/newoverloads.h:61
namespace ns_ourMalloc {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Allocate(void*, void*, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void ourMalloc(void* aSize)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Allocate(MemoryManager_Instance_cbuffer, aSize, 0, 0);
}
}   // namespace ns_ourMalloc

// @f4 0x1400273b0  Havok/common/base/object/HkReferencedObject.inl:149
namespace ns_hkReferencedObject_removeReference {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class hkBaseObject
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
};

class hkReferencedObject : public hkBaseObject
{
public:
    unsigned int m_memSizeAndRefCount; // +0x8
    void removeReference() const;
};

// src: PC_PDB_2019 0x1400273b0
void hkReferencedObject::removeReference() const
{
    hkReferencedObject* o = const_cast<hkReferencedObject*>(this);
    if (((o->m_memSizeAndRefCount >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m_memSizeAndRefCount;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->deleteThisReferencedObject();
        }
    }
}
}   // namespace ns_hkReferencedObject_removeReference

// @f4 0x1400273f0  Havok/physics/physics/collide/query/collector/hknpClosestHitCollector.inl:21
namespace ns_hknpClosestHitCollector_reset {
struct hknpClosestHitCollector;

struct hknpClosestHitCollector
{
    uint8_t pad0[0x10];
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    int m_hit_m_fraction; // +0x40
    uint8_t pad44[0x4];
    int m_hit_m_queryBodyInfo_m_bodyId; // +0x48
    unsigned short m_hit_m_queryBodyInfo_m_shapeMaterialId; // +0x4c
    uint8_t pad4e[0x2];
    unsigned int m_hit_m_queryBodyInfo_m_shapeKey; // +0x50
    int m_hit_m_queryBodyInfo_m_shapeCollisionFilterInfo; // +0x54
    void* m_hit_m_queryBodyInfo_m_shapeUserData; // +0x58
    int m_hit_m_hitBodyInfo_m_bodyId; // +0x60
    unsigned short m_hit_m_hitBodyInfo_m_shapeMaterialId; // +0x64
    uint8_t pad66[0x2];
    unsigned int m_hit_m_hitBodyInfo_m_shapeKey; // +0x68
    int m_hit_m_hitBodyInfo_m_shapeCollisionFilterInfo; // +0x6c
    void* m_hit_m_hitBodyInfo_m_shapeUserData; // +0x70
    void* m78; // +0x78
    unsigned char m_hasHit; // +0x80
};


extern __m128 g_vectorfConstants_34_m128_f32_0;

int hknpClosestHitCollector_reset(hknpClosestHitCollector* apArg1)
{
    apArg1->m10 = g_vectorfConstants_34_m128_f32_0;
    apArg1->m78 = 0;
    apArg1->m_hit_m_fraction = 0x7f7fffee;
    apArg1->m20 = _mm_setzero_ps();
    apArg1->m30 = _mm_setzero_ps();
    (&apArg1->m_hit_m_queryBodyInfo_m_bodyId)[0] = 0x7fffffff;
    apArg1->m_hit_m_queryBodyInfo_m_shapeKey = 0xffffffff;
    apArg1->m_hit_m_queryBodyInfo_m_shapeMaterialId = 0xffff;
    apArg1->m_hit_m_queryBodyInfo_m_shapeCollisionFilterInfo = 0;
    apArg1->m_hit_m_queryBodyInfo_m_shapeUserData = 0;
    apArg1->m_hit_m_hitBodyInfo_m_bodyId = 0x7fffffff;
    apArg1->m_hit_m_hitBodyInfo_m_shapeKey = 0xffffffff;
    apArg1->m_hit_m_hitBodyInfo_m_shapeMaterialId = 0xffff;
    apArg1->m_hit_m_hitBodyInfo_m_shapeCollisionFilterInfo = 0;
    apArg1->m_hit_m_hitBodyInfo_m_shapeUserData = 0;
    apArg1->m_hasHit = 0;
    return 0xffff;
}
}   // namespace ns_hknpClosestHitCollector_reset

// @f4 0x140027460  Havok/geometry/internal/types/hkcdRay.inl:24
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define g_vectorfConstants g_vectorfConstants_2


static __forceinline void hkcdRay_setDirection(hkVector4fParameter direction, hkSimdFloat32Parameter fraction, hkcdRay* ray)
{
    hkVector4f directionV;
    directionV.setXYZ_W(direction, fraction);
    directionV.zeroIfTrue(directionV.equalZero());

    hkVector4f invDirection; invDirection.setReciprocal<HK_ACC_MID, HK_DIV_SET_MAX>(directionV);
    invDirection.setInt24W(int(directionV.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
    ray->m_direction = directionV;
    ray->m_invDirection = invDirection;
}

void hkcdRay::setEndPoints(hkVector4fParameter start, hkVector4fParameter end, hkSimdFloat32Parameter fraction)
{
    hkVector4f direction; direction.setSub(end, start);
    hkcdRay_setDirection(direction, fraction, this);
    m_origin = start;
}
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x1429a0a80  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureRange {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureRange();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureRange() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureRange);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureRange

// @f4 0x1429a0ab0  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureRange(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429a0ac0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureRange {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureRange();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureRange()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureRange);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureRange

// @f4 0x1429a0ad0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureRange {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureRange();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureRange()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureRange);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureRange

// @f4 0x1429a0ae0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureRange {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureRange();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureRange()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureRange);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureRange

// @f4 0x1429a0af0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureRange {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureRange();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureRange()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureRange);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureRange

// @f4 0x1429a0b00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureRange {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureRange();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureRange()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureRange);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureRange

// @f4 0x1429a0b10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureRange {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureRange();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureRange()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureRange);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureRange

// @f4 0x1429a0b20  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureRange {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureRange();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureRange() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureRange);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureRange

// @f4 0x1429a0b40  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes_BGSProcedureRange {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes_BGSProcedureRange();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes_BGSProcedureRange() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes_BGSProcedureRange);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes_BGSProcedureRange

// @f4 0x1429a0b60  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureRange {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureRange();
extern uint64_t BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureRange() {
    BSFixedString_ctor(&BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureRange);
}
}   // namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureRange

// @f4 0x1429a0b80  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureRange {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureRange();
extern uint64_t BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureRange() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureRange);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureRange

// @f4 0x1429a0ba0  shared/ai/BGSTypedItem.h:57
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName();
extern uint64_t BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName);
}

// @f4 0x1429a0bc0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureRange {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureRange();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeProcedure;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureRange() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureRange);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureRange

// @f4 0x1429a0be0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureRange {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureRange();
extern uint64_t BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureRange() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureRange);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureRange

// @f4 0x1429a0c00  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureRange {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureRange();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureRange()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureRange);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureRange

// @f4 0x1429a0c20  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureRange {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureRange();
extern uint64_t BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureRange() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureRange);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureRange

// @f4 0x1429a0c40  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureRange {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureRange();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureRange() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureRange);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureRange

// @f4 0x1429a0c60  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureRange {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureRange();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureRange() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureRange);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureRange

// @f4 0x1429a0c80  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureRange {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureRange();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureRange() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureRange);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureRange

// @f4 0x1429a0ca0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureRange {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureRange();
extern uint64_t BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureRange() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureRange);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureRange

// @f4 0x1429a0cc0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureRange {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureRange();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureRange() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureRange);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureRange

// @f4 0x1429a0ce0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSProcedureRange {
extern float DEG_1_BGSProcedureRange;
extern float DEG_15_BGSProcedureRange;

// Derives one global setting from another at startup.
void init_DEG_15_BGSProcedureRange()
{
    DEG_15_BGSProcedureRange = DEG_1_BGSProcedureRange * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSProcedureRange

// @f4 0x1429a0d00  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSProcedureRange {
extern float DEG_TO_RAD_BGSProcedureRange;
extern float DEG_1_BGSProcedureRange;

void init_DEG_1_BGSProcedureRange()
{
    DEG_1_BGSProcedureRange = DEG_TO_RAD_BGSProcedureRange;
}
}   // namespace ns_init_DEG_1_BGSProcedureRange

// @f4 0x1429a0d20  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSProcedureRange[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureRange()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSProcedureRange, 0);
}

// @f4 0x1429a0d30  shared/ai/BGSProcedureRange.cpp:156
namespace ns_init_bRangingDebugDraw {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bRangingDebugDraw;   // INISetting "bRangingDebugDraw:Pathfinding"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bRangingDebugDraw();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bRangingDebugDraw:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bRangingDebugDraw:Pathfinding" (the key of the setting at bRangingDebugDraw)
void InitINISetting_bRangingDebugDraw_Pathfinding()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bRangingDebugDraw);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bRangingDebugDraw);
}
}   // namespace ns_init_bRangingDebugDraw

// @f4 0x1429a0df0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureRange {
extern float fHk2BSScaleSC_BGSProcedureRange;
extern float fBS2HkScaleSC_BGSProcedureRange;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSProcedureRange()
{
    fBS2HkScaleSC_BGSProcedureRange = 1.0f / fHk2BSScaleSC_BGSProcedureRange;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureRange

// @f4 0x1429a0e10  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureRange {
extern float DEG_15_BGSProcedureRange;
extern float fMaxAngleToConsiderForwardC_BGSProcedureRange;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureRange()
{
    fMaxAngleToConsiderForwardC_BGSProcedureRange = DEG_15_BGSProcedureRange;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureRange

// @f4 0x1429a0e30  bsanimation/AnimationSpeedInformation.h:148
extern float DEG_15_BGSProcedureRange;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureRange;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureRange()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureRange = DEG_15_BGSProcedureRange;
}

// @f4 0x1429a0ec0  shared/ai/BGSProcedureRange.cpp:276
namespace ns_init_fMinDistToRunC {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fMinDistToRunC;
void DestroyINISetting_fMinDistToRun_Pathing();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fMinDistToRun:Pathing"
void InitINISetting_fMinDistToRun_Pathing()
{
    INISettingCollection::Register(&fMinDistToRunC, 1400.0f);
    atexit_atonexit(DestroyINISetting_fMinDistToRun_Pathing);
}
}   // namespace ns_init_fMinDistToRunC

// @f4 0x1429a0f30  shared/ai/BGSProcedureRange.cpp:278
namespace ns_init_fMinDistToWalkFastC {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fMinDistToWalkFastC;
void DestroyINISetting_fMinDistToWalkFast_Pathing();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fMinDistToWalkFast:Pathing"
void InitINISetting_fMinDistToWalkFast_Pathing()
{
    INISettingCollection::Register(&fMinDistToWalkFastC, 500.0f);
    atexit_atonexit(DestroyINISetting_fMinDistToWalkFast_Pathing);
}
}   // namespace ns_init_fMinDistToWalkFastC

// @f4 0x1429a0fa0  shared/ai/BGSProcedureRange.cpp:167
namespace ns_init_fRangingComfortZoneEndSC {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fRangingComfortZoneEndSC;
void DestroyGameSetting_fRangingComfortZoneEndSC();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fRangingComfortZoneEndSC"
void InitGameSetting_fRangingComfortZoneEndSC()
{
    GameSettingCollection::Register(&fRangingComfortZoneEndSC, 640.0f);
    atexit_atonexit(DestroyGameSetting_fRangingComfortZoneEndSC);
}
}   // namespace ns_init_fRangingComfortZoneEndSC

// @f4 0x1429a1010  shared/ai/BGSProcedureRange.cpp:168
namespace ns_init_fRangingComfortZoneFalloffDistanceSC {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fRangingComfortZoneFalloffDistanceSC;
void DestroyGameSetting_fRangingComfortZoneFalloffDistanceSC();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fRangingComfortZoneFalloffDistanceSC"
void InitGameSetting_fRangingComfortZoneFalloffDistanceSC()
{
    GameSettingCollection::Register(&fRangingComfortZoneFalloffDistanceSC, 64.0f);
    atexit_atonexit(DestroyGameSetting_fRangingComfortZoneFalloffDistanceSC);
}
}   // namespace ns_init_fRangingComfortZoneFalloffDistanceSC

// @f4 0x1429a1080  shared/ai/BGSProcedureRange.cpp:162
namespace ns_init_fRangingComfortZoneFarHScaleSC {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fRangingComfortZoneFarHScaleSC;
void DestroyGameSetting_fRangingComfortZoneFarHScaleSC();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fRangingComfortZoneFarHScaleSC"
void InitGameSetting_fRangingComfortZoneFarHScaleSC()
{
    GameSettingCollection::Register(&fRangingComfortZoneFarHScaleSC, 2.0f);
    atexit_atonexit(DestroyGameSetting_fRangingComfortZoneFarHScaleSC);
}
}   // namespace ns_init_fRangingComfortZoneFarHScaleSC

// @f4 0x1429a10f0  shared/ai/BGSProcedureRange.cpp:161
namespace ns_init_fRangingComfortZoneNearHScaleSC {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fRangingComfortZoneNearHScaleSC;
void DestroyGameSetting_fRangingComfortZoneNearHScaleSC();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fRangingComfortZoneNearHScaleSC"
void InitGameSetting_fRangingComfortZoneNearHScaleSC()
{
    GameSettingCollection::Register(&fRangingComfortZoneNearHScaleSC, 5.0f);
    atexit_atonexit(DestroyGameSetting_fRangingComfortZoneNearHScaleSC);
}
}   // namespace ns_init_fRangingComfortZoneNearHScaleSC

// @f4 0x1429a1160  shared/ai/BGSProcedureRange.cpp:166
namespace ns_init_fRangingComfortZoneStartSC {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fRangingComfortZoneStartSC;
void DestroyGameSetting_fRangingComfortZoneStartSC();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fRangingComfortZoneStartSC"
void InitGameSetting_fRangingComfortZoneStartSC()
{
    GameSettingCollection::Register(&fRangingComfortZoneStartSC, 256.0f);
    atexit_atonexit(DestroyGameSetting_fRangingComfortZoneStartSC);
}
}   // namespace ns_init_fRangingComfortZoneStartSC

// @f4 0x1429a11d0  shared/ai/BGSProcedureRange.cpp:170
namespace ns_init_fRangingCompanionFailsAtDistanceRatio {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fRangingCompanionFailsAtDistanceRatio;
void DestroyGameSetting_fRangingCompanionFailsAtDistanceRatio();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fRangingCompanionFailsAtDistanceRatio"
void InitGameSetting_fRangingCompanionFailsAtDistanceRatio()
{
    GameSettingCollection::Register(&fRangingCompanionFailsAtDistanceRatio, 5.0f);
    atexit_atonexit(DestroyGameSetting_fRangingCompanionFailsAtDistanceRatio);
}
}   // namespace ns_init_fRangingCompanionFailsAtDistanceRatio

// @f4 0x1429a1240  shared/ai/BGSProcedureRange.cpp:159
namespace ns_init_fRangingGoalRadiusSC {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fRangingGoalRadiusSC;
void DestroyGameSetting_fRangingGoalRadiusSC();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fRangingGoalRadiusSC"
void InitGameSetting_fRangingGoalRadiusSC()
{
    GameSettingCollection::Register(&fRangingGoalRadiusSC, 32.0f);
    atexit_atonexit(DestroyGameSetting_fRangingGoalRadiusSC);
}
}   // namespace ns_init_fRangingGoalRadiusSC

// @f4 0x1429a12b0  shared/ai/BGSProcedureRange.cpp:163
namespace ns_init_fRangingLeaderLOSHScaleSC {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fRangingLeaderLOSHScaleSC;
void DestroyGameSetting_fRangingLeaderLOSHScaleSC();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fRangingLeaderLOSHScaleSC"
void InitGameSetting_fRangingLeaderLOSHScaleSC()
{
    GameSettingCollection::Register(&fRangingLeaderLOSHScaleSC, 1.5f);
    atexit_atonexit(DestroyGameSetting_fRangingLeaderLOSHScaleSC);
}
}   // namespace ns_init_fRangingLeaderLOSHScaleSC

// @f4 0x1429a1390  shared/ai/BGSProcedureRange.cpp:157
namespace ns_init_fRangingSearchDistanceSC {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fRangingSearchDistanceSC;
void DestroyGameSetting_fRangingSearchDistanceSC();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fRangingSearchDistanceSC"
void InitGameSetting_fRangingSearchDistanceSC()
{
    GameSettingCollection::Register(&fRangingSearchDistanceSC, 760.0f);
    atexit_atonexit(DestroyGameSetting_fRangingSearchDistanceSC);
}
}   // namespace ns_init_fRangingSearchDistanceSC

// @f4 0x1429a1400  shared/ai/BGSProcedureRange.cpp:160
namespace ns_init_fRangingStickyHScaleSC {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fRangingStickyHScaleSC;
void DestroyGameSetting_fRangingStickyHScaleSC();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fRangingStickyHScaleSC"
void InitGameSetting_fRangingStickyHScaleSC()
{
    GameSettingCollection::Register(&fRangingStickyHScaleSC, 2.0f);
    atexit_atonexit(DestroyGameSetting_fRangingStickyHScaleSC);
}
}   // namespace ns_init_fRangingStickyHScaleSC

// @f4 0x1429a1470  shared/ai/BGSProcedureRange.cpp:165
namespace ns_init_fRangingTargetDirDoesNotCrossLeaderHScaleSC {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fRangingTargetDirDoesNotCrossLeaderHScaleSC;
void DestroyGameSetting_fRangingTargetDirDoesNotCrossLeaderHScaleSC();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fRangingTargetDirDoesNotCrossLeaderHScaleSC"
void InitGameSetting_fRangingTargetDirDoesNotCrossLeaderHScaleSC()
{
    GameSettingCollection::Register(&fRangingTargetDirDoesNotCrossLeaderHScaleSC, 4.0f);
    atexit_atonexit(DestroyGameSetting_fRangingTargetDirDoesNotCrossLeaderHScaleSC);
}
}   // namespace ns_init_fRangingTargetDirDoesNotCrossLeaderHScaleSC

// @f4 0x1429a14e0  shared/ai/BGSProcedureRange.cpp:164
namespace ns_init_fRangingTargetInCameraFrustumHScaleSC {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fRangingTargetInCameraFrustumHScaleSC;
void DestroyGameSetting_fRangingTargetInCameraFrustumHScaleSC();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fRangingTargetInCameraFrustumHScaleSC"
void InitGameSetting_fRangingTargetInCameraFrustumHScaleSC()
{
    GameSettingCollection::Register(&fRangingTargetInCameraFrustumHScaleSC, 2.5f);
    atexit_atonexit(DestroyGameSetting_fRangingTargetInCameraFrustumHScaleSC);
}
}   // namespace ns_init_fRangingTargetInCameraFrustumHScaleSC

// @f4 0x1429a1550  shared/ai/BGSProcedureRange.cpp:158
namespace ns_init_fRangingearchHeightSC {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fRangingearchHeightSC;
void DestroyGameSetting_fRangingearchHeightSC();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fRangingearchHeightSC"
void InitGameSetting_fRangingearchHeightSC()
{
    GameSettingCollection::Register(&fRangingearchHeightSC, 64.0f);
    atexit_atonexit(DestroyGameSetting_fRangingearchHeightSC);
}
}   // namespace ns_init_fRangingearchHeightSC

// @f4 0x1429a15c0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureRange {
extern float DEG_1_BGSProcedureRange;
extern float fSmallAngleS_BGSProcedureRange;

void init_Movement_Constants_fSmallAngleS_BGSProcedureRange()
{
    fSmallAngleS_BGSProcedureRange = DEG_1_BGSProcedureRange;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureRange

// @f4 0x1429a15e0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureRange {
extern float DEG_1_BGSProcedureRange;
extern float fSmallAngleSpeedS_BGSProcedureRange;

void init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureRange()
{
    fSmallAngleSpeedS_BGSProcedureRange = DEG_1_BGSProcedureRange;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureRange

// @f4 0x1429a1600  shared/ai/BGSProcedureRange.cpp:418
namespace ns_init_kProcedureRangeParamTypes {
// Fills the parameter table of a package procedure (MaxRadius, MaxDistance, Offset, ...): each entry pairs a
// parameter name with the shared type check for its data type (a function-local static, constructed
// once and destroyed at exit).

// The type check of one package data type (BGSPackageDataTypeCheck<T>).  src: RTTI
struct PackageDataTypeCheck
{
    const void* vtable;
};

// One parameter of the table.
struct PackageDataParam
{
    const char* name;                    // 0x00
    PackageDataTypeCheck* typeCheck;     // 0x08
    bool unk10;                          // 0x10
};

extern const char BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_vftable;   // BGSPackageDataTypeCheck<IAITarget> vtable  src: RTTI
extern PackageDataTypeCheck BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
extern uint32_t BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef;
void atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataRef();
extern const char BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;   // BGSPackageDataTypeCheck<BGSPackageDataBool> vtable  src: RTTI
extern PackageDataTypeCheck BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
extern uint32_t BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool;
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool();
extern const char BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;   // BGSPackageDataTypeCheck<BGSPackageDataFloat> vtable  src: RTTI
extern PackageDataTypeCheck BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
extern uint32_t BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat;
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat();
extern const char BGSPackageDataTypeCheck_BGSPackageDataInt_BGSPackageDataInt_vftable;   // BGSPackageDataTypeCheck<BGSPackageDataInt> vtable  src: RTTI
extern PackageDataTypeCheck BGSPackageDataTypeCheck_Instance_BGSPackageDataInt;
extern uint32_t BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataInt;
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataInt();
extern PackageDataParam kProcedureRangeParamTypes_2[15];

int atexit_atonexit(void (*function)());

void init_kProcedureRangeParamTypes()
{
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat.vtable = &BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    }
    kProcedureRangeParamTypes_2[0].typeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    kProcedureRangeParamTypes_2[0].unk10 = false;
    kProcedureRangeParamTypes_2[1].name = "MaxRadius";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat.vtable = &BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    }
    kProcedureRangeParamTypes_2[1].typeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    kProcedureRangeParamTypes_2[1].unk10 = false;
    kProcedureRangeParamTypes_2[2].name = "MaxDistance";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat.vtable = &BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    }
    kProcedureRangeParamTypes_2[2].typeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    kProcedureRangeParamTypes_2[2].unk10 = false;
    kProcedureRangeParamTypes_2[3].name = "Offset";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat.vtable = &BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    }
    kProcedureRangeParamTypes_2[3].typeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    kProcedureRangeParamTypes_2[3].unk10 = false;
    kProcedureRangeParamTypes_2[4].name = "Meander";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataBool.vtable = &BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureRangeParamTypes_2[4].typeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    kProcedureRangeParamTypes_2[4].unk10 = false;
    kProcedureRangeParamTypes_2[5].name = "MeanderMinAmplitude";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat.vtable = &BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    }
    kProcedureRangeParamTypes_2[5].typeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    kProcedureRangeParamTypes_2[5].unk10 = false;
    kProcedureRangeParamTypes_2[6].name = "MeanderMaxAmplitude";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat.vtable = &BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    }
    kProcedureRangeParamTypes_2[6].typeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    kProcedureRangeParamTypes_2[6].unk10 = false;
    kProcedureRangeParamTypes_2[7].name = "MeanderMinWavelength";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat.vtable = &BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    }
    kProcedureRangeParamTypes_2[7].typeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    kProcedureRangeParamTypes_2[7].unk10 = false;
    kProcedureRangeParamTypes_2[8].name = "MeanderMaxWavelength";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat.vtable = &BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    }
    kProcedureRangeParamTypes_2[8].typeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    kProcedureRangeParamTypes_2[8].unk10 = false;
    kProcedureRangeParamTypes_2[9].name = "IdleWanderMinRadius";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat.vtable = &BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    }
    kProcedureRangeParamTypes_2[9].typeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    kProcedureRangeParamTypes_2[9].unk10 = false;
    kProcedureRangeParamTypes_2[10].name = "IdleWanderMaxRadius";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat.vtable = &BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    }
    kProcedureRangeParamTypes_2[10].typeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    kProcedureRangeParamTypes_2[10].unk10 = false;
    kProcedureRangeParamTypes_2[11].name = "Leader";
    if (!(BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef |= 1;
        BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance.vtable = &BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataRef);
    }
    kProcedureRangeParamTypes_2[11].typeCheck = &BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
    kProcedureRangeParamTypes_2[11].unk10 = false;
    kProcedureRangeParamTypes_2[12].name = "IdleWhenLeaderStops";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataBool.vtable = &BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureRangeParamTypes_2[12].typeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    kProcedureRangeParamTypes_2[12].unk10 = false;
    kProcedureRangeParamTypes_2[13].name = "FormationGroup";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataInt & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataInt |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataInt.vtable = &BGSPackageDataTypeCheck_BGSPackageDataInt_BGSPackageDataInt_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataInt);
    }
    kProcedureRangeParamTypes_2[13].typeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataInt;
    kProcedureRangeParamTypes_2[13].unk10 = false;
    kProcedureRangeParamTypes_2[14].name = "FormationRowSpacing";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat.vtable = &BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    }
    kProcedureRangeParamTypes_2[14].typeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    kProcedureRangeParamTypes_2[14].unk10 = false;
}
}   // namespace ns_init_kProcedureRangeParamTypes

// @f4 0x1429a1a50  shared/ai/BGSProcedureRange.cpp:169
namespace ns_init_uRangingCompanionFailsBeforeWarpAttempt {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char uRangingCompanionFailsBeforeWarpAttempt[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_uRangingCompanionFailsBeforeWarpAttempt();
int atexit_atonexit(void (*callback)());

// src: string uRangingCompanionFailsBeforeWarpAttempt; registers the game setting and its exit handler.
int RegisteruRangingCompanionFailsBeforeWarpAttempt() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(uRangingCompanionFailsBeforeWarpAttempt);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_uRangingCompanionFailsBeforeWarpAttempt);
}
}   // namespace ns_init_uRangingCompanionFailsBeforeWarpAttempt

// @f4 0x1429a1ab0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureRange {
extern "C" float fBS2HkScaleSC_BGSProcedureRange;
extern "C" float vBS2HkScaleSC_BGSProcedureRange;
extern "C" float vBS2HkScaleSC_m128_f32_1_BGSProcedureRange;
extern "C" float vBS2HkScaleSC_m128_f32_2_BGSProcedureRange;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_BGSProcedureRange()
{
    float v = fBS2HkScaleSC_BGSProcedureRange;
    vBS2HkScaleSC_BGSProcedureRange = v;
    vBS2HkScaleSC_m128_f32_1_BGSProcedureRange = v;
    vBS2HkScaleSC_m128_f32_2_BGSProcedureRange = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureRange

// @f4 0x1429a1ae0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureRange {
// init_bhkConvert_vHk2BSScaleSC_BGSProcedureRange: static initialiser: sets all three components of the global point
// vHk2BSScaleSC_BGSProcedureRange to the global value fHk2BSScaleSC_BGSProcedureRange.

extern float fHk2BSScaleSC_BGSProcedureRange;
extern Point3 vHk2BSScaleSC_BGSProcedureRange;

void init_bhkConvert_vHk2BSScaleSC_BGSProcedureRange()
{
    float value = fHk2BSScaleSC_BGSProcedureRange;
    vHk2BSScaleSC_BGSProcedureRange.x = value;
    vHk2BSScaleSC_BGSProcedureRange.y = value;
    vHk2BSScaleSC_BGSProcedureRange.z = value;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureRange

// @f4 0x142b51bc0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureRange {
// Reference-counted object: virtual slots, then a 32-bit count.
struct NiRefObject {
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    long m_uiRefCount;
};

// One table entry: an object pointer and an unused 64-bit field.
struct CountedEntry {
    NiRefObject* object;
    uint64_t field_8;
};

extern CountedEntry BSTSingletonSDMBase_pinstanceS_Pathing;

// Walks the table backwards from its end, releasing each object reference.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureRange() {
    int index = 0x1fffff;
    CountedEntry* cursor = &BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; index >= 0; --index) {
        --cursor;
        NiRefObject* object = cursor->object;
        if (object != 0) {
            if ((_InterlockedDecrement(&object->m_uiRefCount) & 0x3ff) == 0) {
                object->VirtualSlot1();
            }
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureRange

// @f4 0x142b51c20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureRange {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureRange()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureRange

// @f4 0x142b51c30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureRange {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureRange()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureRange

// @f4 0x142b51c40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureRange {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureRange()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureRange

// @f4 0x142b51c50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureRange {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureRange()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureRange

// @f4 0x142b51c60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureRange {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureRange()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureRange

// @f4 0x142b51c70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureRange {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureRange()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureRange

// @f4 0x142b51c80
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureRange {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureRange() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureRange

// @f4 0x142b51c90
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes_BGSProcedureRange {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes_BGSProcedureRange() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes_BGSProcedureRange

// @f4 0x142b51ca0
namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureRange {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureRange() { BSFixedString_dtor(&BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureRange

// @f4 0x142b51cb0
namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureRange {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureRange() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureRange

// @f4 0x142b51cc0
namespace ns_atexit_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName

// @f4 0x142b51cd0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureRange() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure); }

// @f4 0x142b51ce0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureRange {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureRange() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureRange

// @f4 0x142b51cf0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureRange {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureRange() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureRange

// @f4 0x142b51d00
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureRange {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureRange() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureRange

// @f4 0x142b51d10
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureRange {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureRange() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureRange

// @f4 0x142b51d20
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureRange {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureRange() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureRange

// @f4 0x142b51d30
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureRange {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureRange() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureRange

// @f4 0x142b51d40
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureRange {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureRange() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureRange

// @f4 0x142b51d50
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureRange {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureRange() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureRange

// @f4 0x142b51d60
namespace ns_atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataInt {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IPackageDataTypeCheck_vftable;
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataInt;

void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataInt()
{
    BGSPackageDataTypeCheck_Instance_BGSPackageDataInt = &IPackageDataTypeCheck_vftable;
}
}   // namespace ns_atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataInt

// @f4 0x142b51d70
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedure_vftable;
extern void* autoRegBGSProcedureRange;

void atexit_BGSProcedureRange_InitSDM_autoRegBGSProcedureRange()
{
    autoRegBGSProcedureRange = &IBSTCreator_IProcedure_vftable;
}

// @f4 0x142b51d80
namespace ns_atexit_bRangingDebugDraw {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bRangingDebugDraw:Pathfinding".
extern SettingT<INISettingCollection> bRangingDebugDraw;

// Exit-time destructor of the INI setting "bRangingDebugDraw:Pathfinding".  src: STRING "bRangingDebugDraw:Pathfinding" (the setting's key)
void DestroyINISetting_bRangingDebugDraw_Pathfinding()
{
    bRangingDebugDraw.~SettingT();
}
}   // namespace ns_atexit_bRangingDebugDraw

// @f4 0x142b51e00
namespace ns_atexit_fMinDistToJogC {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fMinDistToJog:Pathing".
extern SettingT<INISettingCollection> fMinDistToJogC;

// Exit-time destructor of the INI setting "fMinDistToJog:Pathing".  src: STRING "fMinDistToJog:Pathing" (the setting's key)
void DestroyINISetting_fMinDistToJog_Pathing()
{
    fMinDistToJogC.~SettingT();
}
}   // namespace ns_atexit_fMinDistToJogC

// @f4 0x142b51e40
namespace ns_atexit_fMinDistToRunC {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fMinDistToRun:Pathing".
extern SettingT<INISettingCollection> fMinDistToRunC;

// Exit-time destructor of the INI setting "fMinDistToRun:Pathing".  src: STRING "fMinDistToRun:Pathing" (the setting's key)
void DestroyINISetting_fMinDistToRun_Pathing()
{
    fMinDistToRunC.~SettingT();
}
}   // namespace ns_atexit_fMinDistToRunC

// @f4 0x142b51e80
namespace ns_atexit_fMinDistToWalkFastC {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fMinDistToWalkFast:Pathing".
extern SettingT<INISettingCollection> fMinDistToWalkFastC;

// Exit-time destructor of the INI setting "fMinDistToWalkFast:Pathing".  src: STRING "fMinDistToWalkFast:Pathing" (the setting's key)
void DestroyINISetting_fMinDistToWalkFast_Pathing()
{
    fMinDistToWalkFastC.~SettingT();
}
}   // namespace ns_atexit_fMinDistToWalkFastC

// @f4 0x142b51ec0
namespace ns_atexit_fRangingComfortZoneEndSC {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fRangingComfortZoneEndSC".
extern SettingT<GameSettingCollection> fRangingComfortZoneEndSC;

// Exit-time destructor of the game setting "fRangingComfortZoneEndSC".  src: STRING "fRangingComfortZoneEndSC" (the setting's key)
void DestroyGameSetting_fRangingComfortZoneEndSC()
{
    fRangingComfortZoneEndSC.~SettingT();
}
}   // namespace ns_atexit_fRangingComfortZoneEndSC

// @f4 0x142b51f00
namespace ns_atexit_fRangingComfortZoneFalloffDistanceSC {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fRangingComfortZoneFalloffDistanceSC".
extern SettingT<GameSettingCollection> fRangingComfortZoneFalloffDistanceSC;

// Exit-time destructor of the game setting "fRangingComfortZoneFalloffDistanceSC".  src: STRING "fRangingComfortZoneFalloffDistanceSC" (the setting's key)
void DestroyGameSetting_fRangingComfortZoneFalloffDistanceSC()
{
    fRangingComfortZoneFalloffDistanceSC.~SettingT();
}
}   // namespace ns_atexit_fRangingComfortZoneFalloffDistanceSC

// @f4 0x142b51f40
namespace ns_atexit_fRangingComfortZoneFarHScaleSC {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fRangingComfortZoneFarHScaleSC".
extern SettingT<GameSettingCollection> fRangingComfortZoneFarHScaleSC;

// Exit-time destructor of the game setting "fRangingComfortZoneFarHScaleSC".  src: STRING "fRangingComfortZoneFarHScaleSC" (the setting's key)
void DestroyGameSetting_fRangingComfortZoneFarHScaleSC()
{
    fRangingComfortZoneFarHScaleSC.~SettingT();
}
}   // namespace ns_atexit_fRangingComfortZoneFarHScaleSC

// @f4 0x142b51f80
namespace ns_atexit_fRangingComfortZoneNearHScaleSC {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fRangingComfortZoneNearHScaleSC".
extern SettingT<GameSettingCollection> fRangingComfortZoneNearHScaleSC;

// Exit-time destructor of the game setting "fRangingComfortZoneNearHScaleSC".  src: STRING "fRangingComfortZoneNearHScaleSC" (the setting's key)
void DestroyGameSetting_fRangingComfortZoneNearHScaleSC()
{
    fRangingComfortZoneNearHScaleSC.~SettingT();
}
}   // namespace ns_atexit_fRangingComfortZoneNearHScaleSC

// @f4 0x142b51fc0
namespace ns_atexit_fRangingComfortZoneStartSC {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fRangingComfortZoneStartSC".
extern SettingT<GameSettingCollection> fRangingComfortZoneStartSC;

// Exit-time destructor of the game setting "fRangingComfortZoneStartSC".  src: STRING "fRangingComfortZoneStartSC" (the setting's key)
void DestroyGameSetting_fRangingComfortZoneStartSC()
{
    fRangingComfortZoneStartSC.~SettingT();
}
}   // namespace ns_atexit_fRangingComfortZoneStartSC

// @f4 0x142b52000
namespace ns_atexit_fRangingCompanionFailsAtDistanceRatio {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fRangingCompanionFailsAtDistanceRatio".
extern SettingT<GameSettingCollection> fRangingCompanionFailsAtDistanceRatio;

// Exit-time destructor of the game setting "fRangingCompanionFailsAtDistanceRatio".  src: STRING "fRangingCompanionFailsAtDistanceRatio" (the setting's key)
void DestroyGameSetting_fRangingCompanionFailsAtDistanceRatio()
{
    fRangingCompanionFailsAtDistanceRatio.~SettingT();
}
}   // namespace ns_atexit_fRangingCompanionFailsAtDistanceRatio

// @f4 0x142b52040
namespace ns_atexit_fRangingGoalRadiusSC {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fRangingGoalRadiusSC".
extern SettingT<GameSettingCollection> fRangingGoalRadiusSC;

// Exit-time destructor of the game setting "fRangingGoalRadiusSC".  src: STRING "fRangingGoalRadiusSC" (the setting's key)
void DestroyGameSetting_fRangingGoalRadiusSC()
{
    fRangingGoalRadiusSC.~SettingT();
}
}   // namespace ns_atexit_fRangingGoalRadiusSC

// @f4 0x142b52080
namespace ns_atexit_fRangingLeaderLOSHScaleSC {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fRangingLeaderLOSHScaleSC".
extern SettingT<GameSettingCollection> fRangingLeaderLOSHScaleSC;

// Exit-time destructor of the game setting "fRangingLeaderLOSHScaleSC".  src: STRING "fRangingLeaderLOSHScaleSC" (the setting's key)
void DestroyGameSetting_fRangingLeaderLOSHScaleSC()
{
    fRangingLeaderLOSHScaleSC.~SettingT();
}
}   // namespace ns_atexit_fRangingLeaderLOSHScaleSC

// @f4 0x142b520c0
namespace ns_atexit_fRangingRetainCurrentWaypointTimeoutSC {
struct GameSetting
{
    const void* dispatch;
    uint64_t value;
    const char* name;
};

struct GameSettingCollection;
struct GameSettingCollectionDispatch
{
    void (*destroy)(GameSettingCollection* collection);
    bool (*add)(GameSettingCollection* collection, GameSetting* setting);
    bool (*remove)(GameSettingCollection* collection, GameSetting* setting);
};

struct GameSettingCollection
{
    const GameSettingCollectionDispatch* dispatch;
};

extern GameSetting fRangingRetainCurrentWaypointTimeoutSC;
extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;
extern const char SettingT_GameSettingCollection_vftable[];

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(GameSetting* setting);

void atexit_fRangingRetainCurrentWaypointTimeoutSC()
{
    fRangingRetainCurrentWaypointTimeoutSC.dispatch = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    GameSettingCollection* collection = SettingT_GameSettingCollection_pCollection;
    collection->dispatch->remove(collection, &fRangingRetainCurrentWaypointTimeoutSC);
    return Setting_dtor(&fRangingRetainCurrentWaypointTimeoutSC);
}
}   // namespace ns_atexit_fRangingRetainCurrentWaypointTimeoutSC

// @f4 0x142b52100
namespace ns_atexit_fRangingSearchDistanceSC {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fRangingSearchDistanceSC".
extern SettingT<GameSettingCollection> fRangingSearchDistanceSC;

// Exit-time destructor of the game setting "fRangingSearchDistanceSC".  src: STRING "fRangingSearchDistanceSC" (the setting's key)
void DestroyGameSetting_fRangingSearchDistanceSC()
{
    fRangingSearchDistanceSC.~SettingT();
}
}   // namespace ns_atexit_fRangingSearchDistanceSC

// @f4 0x142b52140
namespace ns_atexit_fRangingStickyHScaleSC {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fRangingStickyHScaleSC".
extern SettingT<GameSettingCollection> fRangingStickyHScaleSC;

// Exit-time destructor of the game setting "fRangingStickyHScaleSC".  src: STRING "fRangingStickyHScaleSC" (the setting's key)
void DestroyGameSetting_fRangingStickyHScaleSC()
{
    fRangingStickyHScaleSC.~SettingT();
}
}   // namespace ns_atexit_fRangingStickyHScaleSC

// @f4 0x142b52180
namespace ns_atexit_fRangingTargetDirDoesNotCrossLeaderHScaleSC {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fRangingTargetDirDoesNotCrossLeaderHScaleSC".
extern SettingT<GameSettingCollection> fRangingTargetDirDoesNotCrossLeaderHScaleSC;

// Exit-time destructor of the game setting "fRangingTargetDirDoesNotCrossLeaderHScaleSC".  src: STRING "fRangingTargetDirDoesNotCrossLeaderHScaleSC" (the setting's key)
void DestroyGameSetting_fRangingTargetDirDoesNotCrossLeaderHScaleSC()
{
    fRangingTargetDirDoesNotCrossLeaderHScaleSC.~SettingT();
}
}   // namespace ns_atexit_fRangingTargetDirDoesNotCrossLeaderHScaleSC

// @f4 0x142b521c0
namespace ns_atexit_fRangingTargetInCameraFrustumHScaleSC {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fRangingTargetInCameraFrustumHScaleSC".
extern SettingT<GameSettingCollection> fRangingTargetInCameraFrustumHScaleSC;

// Exit-time destructor of the game setting "fRangingTargetInCameraFrustumHScaleSC".  src: STRING "fRangingTargetInCameraFrustumHScaleSC" (the setting's key)
void DestroyGameSetting_fRangingTargetInCameraFrustumHScaleSC()
{
    fRangingTargetInCameraFrustumHScaleSC.~SettingT();
}
}   // namespace ns_atexit_fRangingTargetInCameraFrustumHScaleSC

// @f4 0x142b52200
namespace ns_atexit_fRangingearchHeightSC {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fRangingearchHeightSC".
extern SettingT<GameSettingCollection> fRangingearchHeightSC;

// Exit-time destructor of the game setting "fRangingearchHeightSC".  src: STRING "fRangingearchHeightSC" (the setting's key)
void DestroyGameSetting_fRangingearchHeightSC()
{
    fRangingearchHeightSC.~SettingT();
}
}   // namespace ns_atexit_fRangingearchHeightSC

// @f4 0x142b52240
namespace ns_atexit_uRangingCompanionFailsBeforeWarpAttempt {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "uRangingCompanionFailsBeforeWarpAttempt".
extern SettingT<GameSettingCollection> uRangingCompanionFailsBeforeWarpAttempt;

// Exit-time destructor of the game setting "uRangingCompanionFailsBeforeWarpAttempt".  src: STRING "uRangingCompanionFailsBeforeWarpAttempt" (the setting's key)
void DestroyGameSetting_uRangingCompanionFailsBeforeWarpAttempt()
{
    uRangingCompanionFailsBeforeWarpAttempt.~SettingT();
}
}   // namespace ns_atexit_uRangingCompanionFailsBeforeWarpAttempt

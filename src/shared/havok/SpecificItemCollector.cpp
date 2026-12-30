// Functions of shared/havok/SpecificItemCollector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <string.h>
#include "NiExtraData.h"
#include "NiObject.h"
#include "Setting.h"
#include "havok_base.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "hknpCollisionTypes.h"
#include "Actor.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hknpMaterialIdBaseDiscriminant.h"

// @f4 0x14063b220  bsmain/BSQueuedResourceCollection.h:216
namespace ns_SpecificItemCollector_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool SpecificItemCollector_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_SpecificItemCollector_lambda_3917b636_operator_call

// @f4 0x14063b270  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SpecificItemCollector_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool SpecificItemCollector_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_SpecificItemCollector_lambda_4b841932_operator_call

// @f4 0x14063b2c0  shared/havok/SpecificItemCollector.cpp:28
namespace ns_SpecificItemCollector_ctor_Actor {

struct SpecificItemCollector
{
    void* volatile m0;
    int m_hints;
    uint8_t padc[0x4];
    __m128 m10;
    __m128 m20;
    __m128 m30;
    int m_hit_m_fraction_m_storage;
    uint8_t pad44[0x4];
    int m_hit_m_queryBodyInfo_m_bodyId_m_value;
    unsigned short m_hit_m_queryBodyInfo_m_shapeMaterialId_m_value;
    uint8_t pad4e[0x2];
    unsigned int m_hit_m_queryBodyInfo_m_shapeKey_m_storage;
    unsigned int m_hit_m_queryBodyInfo_m_shapeCollisionFilterInfo_m_storage;
    void* volatile m58;
    int m_hit_m_hitBodyInfo_m_bodyId_m_value;
    unsigned short m_hit_m_hitBodyInfo_m_shapeMaterialId_m_value;
    uint8_t pad66[0x2];
    unsigned int m_hit_m_hitBodyInfo_m_shapeKey_m_storage;
    int m_hit_m_hitBodyInfo_m_shapeCollisionFilterInfo_m_storage;
    void* m_hit_m_hitBodyInfo_m_shapeUserData_m_storage;
    void* m78;
    unsigned char m_hasHit_m_bool;
    uint8_t pad81[0xf];
    volatile int m90;
    float fMinHitFraction;
};

extern __m128 g_vectorfConstants_34_m128_f32_0;
extern unsigned char hknpCollisionQueryCollector_vftable[];
extern unsigned char hknpClosestHitCollector_vftable[];
extern unsigned char SpecificItemCollector_vftable[];
extern "C" void* __stdcall Actor_GetCollisionFilter(void*, void*);

void* SpecificItemCollector_ctor(SpecificItemCollector* apThis, Actor* apMob)
{
    __declspec(align(8)) int ifltr;
    apThis->m0 = hknpCollisionQueryCollector_vftable;
    apThis->m_hints = 0;
    (&apThis->m10)[0] = g_vectorfConstants_34_m128_f32_0;
    apThis->m0 = hknpClosestHitCollector_vftable;
    apThis->m78 = 0;
    apThis->m20 = _mm_setzero_ps();
    apThis->m30 = _mm_setzero_ps();
    (&apThis->m_hit_m_fraction_m_storage)[0] = 0x7f7fffee;
    apThis->m_hit_m_queryBodyInfo_m_bodyId_m_value = 0x7fffffff;
    (&apThis->m_hit_m_queryBodyInfo_m_shapeKey_m_storage)[0] = 0xffffffff;
    apThis->m_hit_m_queryBodyInfo_m_shapeMaterialId_m_value = 0xffff;
    (&apThis->m_hit_m_queryBodyInfo_m_shapeCollisionFilterInfo_m_storage)[0] = 0;
    (&apThis->m58)[0] = 0;
    apThis->m_hit_m_hitBodyInfo_m_bodyId_m_value = 0x7fffffff;
    (&apThis->m_hit_m_hitBodyInfo_m_shapeKey_m_storage)[0] = 0xffffffff;
    apThis->m_hit_m_hitBodyInfo_m_shapeMaterialId_m_value = 0xffff;
    apThis->m_hit_m_hitBodyInfo_m_shapeCollisionFilterInfo_m_storage = 0;
    apThis->m_hit_m_hitBodyInfo_m_shapeUserData_m_storage = 0;
    (&apThis->m10)[0] = g_vectorfConstants_34_m128_f32_0;
    apThis->m78 = 0;
    apThis->m20 = _mm_setzero_ps();
    apThis->m_hit_m_fraction_m_storage = 0x7f7fffee;
    apThis->m30 = _mm_setzero_ps();
    (&apThis->m_hit_m_queryBodyInfo_m_bodyId_m_value)[0] = 0x7fffffff;
    (&apThis->m_hit_m_queryBodyInfo_m_shapeKey_m_storage)[0] = 0xffffffff;
    apThis->m_hit_m_queryBodyInfo_m_shapeMaterialId_m_value = 0xffff;
    (&apThis->m_hit_m_queryBodyInfo_m_shapeCollisionFilterInfo_m_storage)[0] = 0;
    apThis->m58 = 0;
    (&apThis->m_hit_m_hitBodyInfo_m_bodyId_m_value)[0] = 0x7fffffff;
    apThis->m_hit_m_hitBodyInfo_m_shapeKey_m_storage = 0xffffffff;
    (&apThis->m_hit_m_hitBodyInfo_m_shapeMaterialId_m_value)[0] = 0xffff;
    apThis->m_hit_m_hitBodyInfo_m_shapeCollisionFilterInfo_m_storage = 0;
    apThis->m_hit_m_hitBodyInfo_m_shapeUserData_m_storage = 0;
    (&apThis->m_hasHit_m_bool)[0] = 0;
    (&apThis->m0)[0] = SpecificItemCollector_vftable;
    apThis->m90 = 0;
    if (apMob != 0)
    {
        Actor_GetCollisionFilter(apMob, &ifltr);
        apThis->fMinHitFraction = 0.0f;
        apThis->m90 = ifltr;
    }
    return (void*)(apThis);
}
}   // namespace ns_SpecificItemCollector_ctor_Actor

// @f4 0x14063b3e0  shared/havok/SpecificItemCollector.cpp:38
namespace ns_SpecificItemCollector_addHit {

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        hknpMaterialId m_materialId;
        hkUint32 m_shapeKey;
        hkUint32 m_collisionFilterInfo;
        hkUlong m_userData;
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    float m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hkUint32 m_queryType;
    hkUint32 m_hitFlags;
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

private:
    hkUint32 m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

class hknpClosestHitCollector : public hknpCollisionQueryCollector {
public:
    virtual void addHit(const hknpCollisionResult& hit);

private:
    hknpCollisionResult m_hit;
    bool m_hasHit;
};

class CFilter {
public:
    explicit CFilter(hkUint32 filter) { memcpy(&m_filterBits, &filter, sizeof(filter)); }

    hkUint32 layer() const { return m_filterBits.layer; }
    hkUint32 systemGroup() const { return m_filterBits.systemGroup; }

private:
    struct FilterBits {
        hkUint32 layer : 7;
        hkUint32 flags : 9;
        hkUint32 systemGroup : 16;
    };
    FilterBits m_filterBits;
};

class SpecificItemCollector : public hknpClosestHitCollector {
public:
    void addHit(const hknpCollisionResult& hit) override;

private:
    CFilter m_filter;
    float m_minFraction;
};

// src: PC_PDB_2019 0x14063b3e0
void SpecificItemCollector::addHit(const hknpCollisionResult& hit)
{
    if (!(hit.m_fraction >= m_minFraction)) {
        return;
    }
    const CFilter hitFilter(hit.m_hitBodyInfo.m_collisionFilterInfo);
    if (hitFilter.layer() == m_filter.layer() && hitFilter.systemGroup() != m_filter.systemGroup()) {
        return;
    }
    hknpClosestHitCollector::addHit(hit);
}
}   // namespace ns_SpecificItemCollector_addHit

// @f4 0x14063b420  shared/havok/SpecificItemCollector.cpp:62
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x90];
	unsigned int u90;
	unsigned int u94;
};

struct Arg1
{
	unsigned int u0;
};

void SpecificItemCollector_Init(Object* apThis, Arg1* apArg1)
{
	apThis->u94 = 0;
	unsigned int v0 = apArg1->u0;
	apThis->u90 = v0;
}

// @f4 0x14063b440  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* SpecificItemCollector_lambda_44d31f6a_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x14063b450  bsmain/BSQueuedResourceCollection.h:216
namespace ns_SpecificItemCollector_lambda_44d31f6a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool SpecificItemCollector_lambda_44d31f6a_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_SpecificItemCollector_lambda_44d31f6a_operator_call

// @f4 0x14063b4d0  bsmain/BSQueuedResourceCollection.h:216
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool SpecificItemCollector_lambda_8eededc2_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}

// @f4 0x14063b560  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SpecificItemCollector_lambda_f164c41f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool SpecificItemCollector_lambda_f164c41f_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_SpecificItemCollector_lambda_f164c41f_operator_call

// @f4 0x14063b580  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool SpecificItemCollector_lambda_f164c41f_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}

// @f4 0x14063b5d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SpecificItemCollector_lambda_133fb9ab_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool SpecificItemCollector_lambda_133fb9ab_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_SpecificItemCollector_lambda_133fb9ab_operator_call

// @f4 0x14063b620  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SpecificItemCollector_lambda_133fb9ab_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool SpecificItemCollector_lambda_133fb9ab_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_SpecificItemCollector_lambda_133fb9ab_helper_func_cdecl

// @f4 0x14063b690
namespace ns_SpecificItemCollector_scalar_deleting_dtor {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// scalar deleting destructor of a class derived from hkBaseObject, with a fixed-size Havok class allocator
void* SpecificItemCollector_scalar_deleting_dtor(hkBaseObject* self, unsigned int flags)
{
    self->hkBaseObject::~hkBaseObject();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 0x90);
    }
    return self;
}
}   // namespace ns_SpecificItemCollector_scalar_deleting_dtor

// @f4 0x1429d9a40  bsmain/bspointerhandlemanager.h:615
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SpecificItemCollector();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SpecificItemCollector() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SpecificItemCollector);
}

// @f4 0x1429d9a70  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_SpecificItemCollector(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429d9a80  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SpecificItemCollector;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SpecificItemCollector(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SpecificItemCollector);
}

// @f4 0x1429d9a90  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SpecificItemCollector {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SpecificItemCollector;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SpecificItemCollector(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SpecificItemCollector);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SpecificItemCollector

// @f4 0x1429d9aa0  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SpecificItemCollector;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SpecificItemCollector(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SpecificItemCollector);
}

// @f4 0x1429d9ab0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_SpecificItemCollector {
extern float DEG_1_SpecificItemCollector;
extern float real_41700000;
extern float DEG_15_SpecificItemCollector;

void init_DEG_15_SpecificItemCollector()
{
	DEG_15_SpecificItemCollector = real_41700000 * DEG_1_SpecificItemCollector;
}
}   // namespace ns_init_DEG_15_SpecificItemCollector

// @f4 0x1429d9ad0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_SpecificItemCollector;
extern float DEG_1_SpecificItemCollector;

void init_DEG_1_SpecificItemCollector()
{
    DEG_1_SpecificItemCollector = DEG_TO_RAD_SpecificItemCollector;
}

// @f4 0x1429d9af0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_SpecificItemCollector[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_SpecificItemCollector()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_SpecificItemCollector, 0);
}

// @f4 0x1429d9b00  bshavok/bhkconvert.h:58
extern float real_3f800000;
extern float fHk2BSScaleSC_SpecificItemCollector;
extern float fBS2HkScaleSC_SpecificItemCollector;

// Publishes the ratio of the two constants.
void init_bhkConvert_fBS2HkScaleSC_SpecificItemCollector()
{
    fBS2HkScaleSC_SpecificItemCollector = real_3f800000 / fHk2BSScaleSC_SpecificItemCollector;
}

// @f4 0x1429d9b20  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_SpecificItemCollector {
extern float DEG_15_SpecificItemCollector;
extern float fMaxAngleToConsiderForwardC_SpecificItemCollector;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_SpecificItemCollector()
{
    fMaxAngleToConsiderForwardC_SpecificItemCollector = DEG_15_SpecificItemCollector;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_SpecificItemCollector

// @f4 0x1429d9b40  bspathfinding/MovementDefines.h:205
extern float DEG_1_SpecificItemCollector;
extern float fSmallAngleS_SpecificItemCollector;

void init_Movement_Constants_fSmallAngleS_SpecificItemCollector()
{
    fSmallAngleS_SpecificItemCollector = DEG_1_SpecificItemCollector;
}

// @f4 0x1429d9b60  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_SpecificItemCollector {
extern float DEG_1_SpecificItemCollector;
extern float fSmallAngleSpeedS_SpecificItemCollector;

void init_Movement_Constants_fSmallAngleSpeedS_SpecificItemCollector()
{
    fSmallAngleSpeedS_SpecificItemCollector = DEG_1_SpecificItemCollector;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_SpecificItemCollector

// @f4 0x1429d9b80  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_SpecificItemCollector;
extern float vBS2HkScaleSC_SpecificItemCollector;
extern float vBS2HkScaleSC_m128_f32_1_SpecificItemCollector;
extern float vBS2HkScaleSC_m128_f32_2_SpecificItemCollector;

void init_bhkConvert_vBS2HkScaleSC_SpecificItemCollector()
{
	vBS2HkScaleSC_SpecificItemCollector = fBS2HkScaleSC_SpecificItemCollector;
	vBS2HkScaleSC_m128_f32_1_SpecificItemCollector = fBS2HkScaleSC_SpecificItemCollector;
	vBS2HkScaleSC_m128_f32_2_SpecificItemCollector = fBS2HkScaleSC_SpecificItemCollector;
}

// @f4 0x1429d9bb0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_SpecificItemCollector {
extern float fHk2BSScaleSC_SpecificItemCollector;
extern float vHk2BSScaleSC_SpecificItemCollector;
extern float vHk2BSScaleSC_m128_f32_1_SpecificItemCollector;
extern float vHk2BSScaleSC_m128_f32_2_SpecificItemCollector;

void init_bhkConvert_vHk2BSScaleSC_SpecificItemCollector()
{
	vHk2BSScaleSC_SpecificItemCollector = fHk2BSScaleSC_SpecificItemCollector;
	vHk2BSScaleSC_m128_f32_1_SpecificItemCollector = fHk2BSScaleSC_SpecificItemCollector;
	vHk2BSScaleSC_m128_f32_2_SpecificItemCollector = fHk2BSScaleSC_SpecificItemCollector;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_SpecificItemCollector

// @f4 0x142b70570
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142b705d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SpecificItemCollector {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SpecificItemCollector()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SpecificItemCollector

// @f4 0x142b705e0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SpecificItemCollector()
{
}

// @f4 0x142b705f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SpecificItemCollector {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SpecificItemCollector()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SpecificItemCollector

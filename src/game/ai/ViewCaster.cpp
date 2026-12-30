// Functions of game/ai/ViewCaster in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <math.h>
#include <cstdint>
#include "AIProcess.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <utility>
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include <type_traits>
#include "shared/BSTArrayIterator.h"
#include "shared/ChildBounds.h"
#include "shared/ChildCollection.h"
#include "shared/ChildData.h"
#include "shared/ChildListener.h"
#include "shared/ChildShape.h"
#include "shared/CollisionDetector.h"
#include "shared/CollisionQuery.h"
#include "shared/DispatchField.h"
#include "shared/DispatchSource.h"
#include "shared/EventSourceSpinLock.h"
#include "shared/Filter.h"
#include "shared/Form.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/LockFields.h"
#include "shared/ManagedObject.h"
#include "shared/QueryFilterData.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "shared/Shape.h"
#include "shared/SharedObject.h"
#include "shared/Walker.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "shared/hknpMaterialIdDiscriminant.h"
#include "shared/hknpQueryFilterData.h"
#include "shared/hknpShapeKeyPath.h"
#include "BSReadWriteLock.h"
#include "shared/BSTValueRequestEvent.h"
#include "enums/BSContainer.h"
#include "enums/BSEventNotifyControl.h"

// @f4 0x1409ddae0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ViewCaster_lambda_3917b636_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool ViewCaster_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_ViewCaster_lambda_3917b636_operator_call

// @f4 0x1409ddb30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ViewCaster_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ViewCaster_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_ViewCaster_lambda_4b841932_operator_call

// @f4 0x1409ddc10  game/ai/ViewCaster.cpp:113
namespace ns_ViewCasterUpdateData_ctor {
class NiAVObject;
class HandleManager;

enum ACTOR_LIFE_STATE
{
    ACTOR_LIFE_STATE_ALIVE = 0
};

class Actor
{
public:
    ACTOR_LIFE_STATE GetLifeState() const { return static_cast<ACTOR_LIFE_STATE>((uiFlags >> 17) & 0xF); }

    uint8_t unk000[0x130];
    uint32_t uiFlags;
};

class PlayerCharacter
{
public:
    bool CloseEnoughForPlayerToActivate(const TESObjectREFR* apRef) const;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRhs) : iHandle(arRhs.iHandle) {}

    uint32_t iHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
};

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut);
};

template <class T>
class BSTOptional
{
public:
    BSTOptional() : bHasValue(false) {}
    BSTOptional& operator=(const T& arValue)
    {
        if (bHasValue)
            Value = arValue;
        else
        {
            Value = arValue;
            bHasValue = true;
        }
        return *this;
    }

    T Value;
    bool bHasValue;
};

struct ViewCasterData
{
    BSPointerHandle<TESObjectREFR> hActivatePickRef;
    BSPointerHandle<TESObjectREFR> hMagnetismRef;
    BSPointerHandle<TESObjectREFR> hTelekinesisPickRef;
    BSPointerHandle<TESObjectREFR> hDialoguePickRef;
    NiAVObject* pAVObject;
    NiAVObject* pShapeCastAVObject;
    uint32_t uiCollisionGroup;
};

struct ViewCasterUpdateData
{
    ViewCasterUpdateData(const ViewCasterData& arVCData);

    ViewCasterData CurrentVCData;
    bool PlayerShouldActivate;
    BSTOptional<ACTOR_LIFE_STATE> eActorLifeState;
};

extern PlayerCharacter* pPlayer_2;
Actor* GetAsActor_TESForm(TESObjectREFR* apRef);

// src: PC_PDB_2019 0x1409ddc10
ViewCasterUpdateData::ViewCasterUpdateData(const ViewCasterData& arVCData)
    : CurrentVCData(arVCData), PlayerShouldActivate(false)
{
    NiPointer<TESObjectREFR> sppickRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(CurrentVCData.hActivatePickRef, sppickRef);
    NiPointer<TESObjectREFR> spHeld = sppickRef;
    if (spHeld.m_pObject)
    {
        PlayerShouldActivate = pPlayer_2->CloseEnoughForPlayerToActivate(spHeld.m_pObject);
        Actor* pActor = GetAsActor_TESForm(spHeld.m_pObject);
        if (pActor)
            eActorLifeState = pActor->GetLifeState();
        spHeld.m_pObject->DecRefCount();
    }
}
}   // namespace ns_ViewCasterUpdateData_ctor

// @f4 0x1409ddd50  game/ai/ViewCaster.cpp:142
namespace ns_ViewCasterBase_ctor {
// The event source being constructed.  src: reasoned name
struct ViewCasterBase
{
    uint8_t    pad000[0x5c];
    uint8_t    PickContactPoint_hasValue;   // +0x5c
    uint8_t    pad05d[3];
    BSSpinLock field60;   // +0x60
};

// Initialises the event-source base.  src: reasoned name
extern "C" void BSTValueEventSource_ViewCasterUpdateEvent_ctor(ViewCasterBase* self);
// Initialises the spin lock and returns it.  src: reasoned name
extern "C" volatile BSSpinLock* BSReadWriteLock_ctor(BSSpinLock* lock);

// Constructs the event source and its lock.  src: reasoned name
ViewCasterBase* ViewCasterBase_ctor(ViewCasterBase* self)
{
    BSTValueEventSource_ViewCasterUpdateEvent_ctor(self);
    self->PickContactPoint_hasValue = 0;
    *BSReadWriteLock_ctor(&self->field60);
    return self;
}
}   // namespace ns_ViewCasterBase_ctor

// @f4 0x1409ddd80  game/ai/ViewCaster.cpp:147
namespace ns_ViewCasterBase_dtor {
extern const unsigned char BSTEventSink_BSTValueRequestEvent_ViewCasterUpdateEvent_vftable[];
extern const unsigned char BSTValueEventSource_ViewCasterUpdateEvent_vftable[];
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ViewCasterUpdateEvent;

extern void BSTValueEventSource_ViewCasterUpdateEvent_ClearValue(void* a1);
extern void BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_UnregisterSink(void* a1, void* a2);

// ViewCasterBase // src: PDB 1.10.155
struct ViewCasterBase
{
  const void* vftable;                 // +0x00  ViewCasterEvent.__vftable
  char gap0[0x30];                     // +0x08
  unsigned char optionalData;          // +0x38  OptionalValue.AlignedBuffer byte
  char gap1[0x07];                     // +0x39
  bool optionalHasValue;               // +0x40  OptionalValue.hasValue
  char gap2[0x1b];                     // +0x41
  bool pickContactPointHasValue;       // +0x5c  PickContactPoint.hasValue
  char gap3[0x20];                     // +0x5d
};

// ViewCasterBase::~ViewCasterBase // src: PDB 1.10.155
void ViewCasterBase_dtor(ViewCasterBase* this_ptr)
{
  if (this_ptr->pickContactPointHasValue)
    this_ptr->pickContactPointHasValue = false;

  this_ptr->vftable = BSTValueEventSource_ViewCasterUpdateEvent_vftable;

  if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ViewCasterUpdateEvent != 0)
    BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_UnregisterSink((void*)(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ViewCasterUpdateEvent + 0x10), this_ptr);

  BSTValueEventSource_ViewCasterUpdateEvent_ClearValue(this_ptr);

  if (this_ptr->optionalHasValue)
  {
    if (this_ptr->optionalData != 0)
      this_ptr->optionalData = 0;
    this_ptr->optionalHasValue = false;
  }

  this_ptr->vftable = BSTEventSink_BSTValueRequestEvent_ViewCasterUpdateEvent_vftable;
}
}   // namespace ns_ViewCasterBase_dtor

// @f4 0x1409dddf0  game/ai/ViewCaster.cpp:192
namespace ns_ViewCasterBase_QActivatePickRef {
extern "C" void BSReadWriteLock_LockForRead(void* lock);
extern "C" void BSReadWriteLock_UnlockRead(void* lock);
extern "C" uint32_t* ViewCasterBase_GetViewCasterDataRef(void* self);

// src: reasoned name
struct Self
{
    uint8_t m_auGap00[0x60];
    uint8_t m_kLock[8];  // 0x60
};

// src: reasoned name — a scoped lock.
struct Guard
{
    void* m_pLock;

    Guard(void* lock) : m_pLock(lock)
    {
        BSReadWriteLock_LockForRead(lock);
    }

    ~Guard()
    {
        if (m_pLock)
            BSReadWriteLock_UnlockRead(m_pLock);
    }
};

// src: reasoned name — reads the current value under the lock.
uint32_t* ViewCasterBase_QActivatePickRef(Self* self, uint32_t* out)
{
    Guard guard(self->m_kLock);

    uint32_t* value = ViewCasterBase_GetViewCasterDataRef(self);
    *out = *value;

    return out;
}
}   // namespace ns_ViewCasterBase_QActivatePickRef

// @f4 0x1409dde50  game/ai/ViewCaster.cpp:198
namespace ns_ViewCasterBase_QMagnetismRef {
// The value the inner lookup returns; the dword of interest is at +0x04.
// src: reasoned name
struct Result {
    uint32_t pad00;
    uint32_t field04;   // +0x04
};

// The object owning the spin lock at +0x60.  src: reasoned name
struct Object {
    uint8_t    pad000[0x60];
    BSSpinLock lock;    // +0x60
};

extern "C" void BSReadWriteLock_LockForRead(BSSpinLock* lock);
extern "C" void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
extern "C" Result* ViewCasterBase_GetViewCasterDataRef(Object* self);

// Holds the spin lock for the length of the enclosing scope.  src: reasoned name
class LockGuard {
public:
    LockGuard(BSSpinLock& lock) : m_lock(&lock) { BSReadWriteLock_LockForRead(&lock); }
    ~LockGuard()
    {
        if (m_lock != NULL)
            BSReadWriteLock_UnlockRead(m_lock);
    }

    BSSpinLock* m_lock;
};

// Reads the inner value under the object's lock.  src: reasoned name
uint32_t* ViewCasterBase_QMagnetismRef(Object* self, uint32_t* out)
{
    LockGuard guard(self->lock);

    Result* result = ViewCasterBase_GetViewCasterDataRef(self);
    uint32_t& value = result->field04;
    *out = value;

    return out;
}
}   // namespace ns_ViewCasterBase_QMagnetismRef

// @f4 0x1409ddeb0  game/ai/ViewCaster.cpp:204
namespace ns_ViewCasterBase_QTelekinesisPickRef {
struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw();
    void BSReadWriteLock_UnlockRead() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    BSReadWriteLock* lock;
};

struct Entry
{
    char pad00[8];
    uint32_t value;
};

struct ViewCasterBase
{
    char pad00[0x60];
    BSReadWriteLock ViewCasterLock;

    Entry* ViewCasterBase_GetViewCasterDataRef() throw();
    uint32_t* ViewCasterBase_QTelekinesisPickRef(uint32_t* out);
};

uint32_t* ViewCasterBase::ViewCasterBase_QTelekinesisPickRef(uint32_t* out)
{
    BSAutoWriteLock guard(&ViewCasterLock);
    uint32_t* value = &ViewCasterBase_GetViewCasterDataRef()->value;
    *out = *value;
    return out;
}
}   // namespace ns_ViewCasterBase_QTelekinesisPickRef

// @f4 0x1409ddf10  game/ai/ViewCaster.cpp:159
namespace ns_ViewCasterBase_ResetViewCaster {
void BSSpinLock_Lock(BSSpinLock*, unsigned int) throw();
struct ScopedSpinLock
{
    explicit ScopedSpinLock(BSSpinLock* a_lock) throw() : lock(a_lock)
    {
        BSSpinLock_Lock(lock, 0);
    }

    ~ScopedSpinLock() throw()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct WriteGuard {
    explicit WriteGuard(BSReadWriteLock* l) throw() : lock(l) { lock->LockForWrite(); }
    ~WriteGuard() throw() { if (lock) lock->UnlockWrite(); }
    BSReadWriteLock* lock;
};
struct ViewCasterBase {
    char pad[0x40]; bool pending; char pad2[7]; BSSpinLock spin; char pad3[0xc]; bool active; char pad4[3]; BSReadWriteLock rw;
    void BSTValueEventSource_ViewCasterUpdateEvent_ClearValue() throw();
    void ViewCasterBase_ResetViewCaster();
};
void ViewCasterBase::ViewCasterBase_ResetViewCaster() {
    WriteGuard w(&rw);
    bool p;
    {
        ScopedSpinLock s(&spin);
        p = pending;
    }
    if (p) BSTValueEventSource_ViewCasterUpdateEvent_ClearValue();
    if (active) active = false;
}
}   // namespace ns_ViewCasterBase_ResetViewCaster

// @f4 0x1409de140  game/ai/ViewCaster.cpp:169
namespace ns_ViewCasterBase_GetViewCasterDataRef {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint8_t flag);

extern uint64_t emptyDataSC_pAVObject;
extern uint64_t emptyDataSC_pShapeCastAVObject;
extern uint32_t emptyDataSC_uiCollisionGroup;
extern uint32_t S3_ViewCaster;
extern uint32_t emptyDataSC;
extern uint32_t emptyDataSC_hMagnetismRef_iBits;
extern uint32_t emptyDataSC_hTelekinesisPickRef_iBits;
extern uint32_t emptyDataSC_hDialoguePickRef_iBits;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

struct ViewCasterBase
{
    uint8_t unk00[0x08];
    uint8_t unk08[0x38];
    uint8_t ViewCasterEvent_OptionalValue_hasValue;
    uint8_t unk41[0x07];
    BSSpinLock lock;
    void* GetViewCasterDataRef();
};

void*ViewCasterBase::GetViewCasterDataRef()
{
    if ((S3_ViewCaster & 1) == 0)
    {
        S3_ViewCaster |= 1;
        emptyDataSC_pAVObject = 0;
        emptyDataSC_pShapeCastAVObject = 0;
        emptyDataSC_uiCollisionGroup = 0;
        uint32_t value = BSUntypedPointerHandle_21_5_hNull;
        emptyDataSC = value;
        emptyDataSC_hMagnetismRef_iBits = value;
        emptyDataSC_hTelekinesisPickRef_iBits = value;
        emptyDataSC_hDialoguePickRef_iBits = value;
    }

    BSSpinLock* lock = &this->lock;
    BSSpinLock_Lock(lock, 0);

    uint8_t flag = ViewCasterEvent_OptionalValue_hasValue;

    if (lock != 0)
    {
        uint32_t count = lock->lockCount;
        uint32_t next = count - 1;
        if (next == 0)
        {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, count);
        }
        else
        {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }

    void* result;
    if (flag != 0)
        result = unk08;
    else
        result = &emptyDataSC;

    return result;
}
}   // namespace ns_ViewCasterBase_GetViewCasterDataRef

// @f4 0x1409e0530  game/ai/ViewCaster.cpp:1050
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_ViewCaster_TargetPositionIsWithinCommandCone {
#define NIPOINT3COPY_SPECIAL_MEMBERS
namespace ni {
	inline float NiAbs(float fVal) {
		return fVal < 0.0f ? -fVal : fVal;
	}
}

// src: PC_PDB_2019 0x1409e0530

class Actor {
public:
	float GetLooking() const;
};

class PlayerCharacter : public Actor {
};

struct PlayerCamera {
	unsigned char pad0[0x194];
	float fYaw;
};

class CombatUtilities {
public:
	static NiPoint3 GetAngleToProjectedPoint(NiPoint3, NiPoint3);
};

class ViewCaster {
public:
	bool TargetPositionIsWithinCommandCone(const NiPoint3& arCameraPos, const NiPoint3& arTargetPosition);
};

extern PlayerCharacter* pPlayer_2;
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern float real_40490fdb;
extern float real_c0490fdb;
extern const float TWOPI_ViewCaster;
extern const float fTeammateCommandMenuDegrees_uValue_str;
extern float DEG_1_ViewCaster;

bool ViewCaster_TargetPositionIsWithinCommandCone(ViewCaster*, const NiPoint3& arCameraPos, const NiPoint3& arTargetPosition) {
	NiPoint3 rot = CombatUtilities::GetAngleToProjectedPoint(arCameraPos, arTargetPosition);
	float fLooking = pPlayer_2->GetLooking();
	rot.x -= fLooking;
	rot.z -= BSTSingletonSDMBase_pinstanceS_PlayerCamera->fYaw;
	if (rot.z > real_40490fdb)
		rot.z -= TWOPI_ViewCaster;
	else if (rot.z >= real_c0490fdb) {
	} else {
		rot.z += TWOPI_ViewCaster;
	}
	float fConeAngle = DEG_1_ViewCaster * fTeammateCommandMenuDegrees_uValue_str;
	rot.x = ni::NiAbs(rot.x);
	rot.z = ni::NiAbs(rot.z);
	return !(rot.x > fConeAngle) && !(rot.z > fConeAngle);
}
}   // namespace ns_ViewCaster_TargetPositionIsWithinCommandCone
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x1409e0660  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:450
namespace ns_hknpClosestPointFuncs_convexVsConvex_ViewCaster {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

class hkcdVertex : public hkVector4f {};

struct hkRelArrayVertices {
    uint16_t m_size;
    uint16_t m_offset;

    __forceinline const hkcdVertex* begin() const
    {
        return reinterpret_cast<const hkcdVertex*>(reinterpret_cast<const uint8_t*>(this) + m_offset);
    }
};

class hkRefCountedProperties;
class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    hkRefCountedProperties* m_properties;

    __forceinline const class hknpConvexShape* asConvexShape() const
    {
        return (m_flags & 1) ? reinterpret_cast<const class hknpConvexShape*>(this) : 0;
    }
};

class hknpConvexShape : public hknpShape {
public:
    __declspec(align(16)) hkRelArrayVertices m_vertices;
};

struct hknpBodyId {
    uint32_t m_serialAndIndex;

    static __forceinline hknpBodyId invalid()
    {
        hknpBodyId id;
        id.m_serialAndIndex = 0x7fffffff;
        return id;
    }
};

struct hkAabb16 {
    uint16_t m_min[4];
    uint16_t m_max[4];
};

class hknpBody {
public:
    hkTransformf m_transform;
    uint32_t m_flags;
    uint32_t m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
};

struct hknpCollisionQuery {
    hkPadSpu<void*> m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const void*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        uint16_t m_shapeMaterialId;
        hkPadSpu<uint32_t> m_shapeKey;
        hkPadSpu<uint32_t> m_shapeCollisionFilterInfo;
        hkPadSpu<uint64_t> m_shapeUserData;

        __forceinline BodyInfo()
        {
            m_bodyId.m_serialAndIndex = 0x7fffffff;
            m_shapeMaterialId = 0xffff;
            m_shapeKey = 0xffffffff;
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    uint64_t m_queryType;

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_queryType = 4;
    }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdGsk {
    enum GetClosestPointStatus { STATUS_OK = 0 };
    struct GetClosestPointInput {
        hkTransformf m_aTb;
        hkPadSpu<uint32_t> m_handlePenetration;
        hkSimdFloat32 m_coreCollisionTolerance;
        hkPadSpu<float> m_terminationGrowthRate;

        __forceinline GetClosestPointInput()
        {
            m_handlePenetration = 0;
            m_coreCollisionTolerance = hkSimdFloat32::fromFloat(3.40282e+38f);
            m_terminationGrowthRate = 1.4f;
        }
    };
    struct Cache {
        uint8_t m_vertexIds[4];
        uint8_t m_dimAb;

        __forceinline void initEmpty()
        {
            *reinterpret_cast<uint32_t*>(m_vertexIds) = 0;
            m_dimAb = 0x41;
        }
    };
    struct GetClosestPointOutput {
        hkSimdFloat32 m_distance;
        hkVector4f m_normalInA;
        hkVector4f m_pointAinA;
    };
    GetClosestPointStatus __cdecl getClosestPoint(
        const hkcdVertex* vertsA, int numVertsA,
        const hkcdVertex* vertsB, int numVertsB,
        const GetClosestPointInput& input, Cache* __restrict cache, GetClosestPointOutput& output);
}

class hkLifoAccess : public hkLifoAllocator {
public:
    __forceinline void* alloc128(int numBytes)
    {
        void* next = static_cast<char*>(m_cur) + numBytes;
        if (numBytes <= m_slabSize && hkUlong(next) <= hkUlong(m_end)) {
            void* ret = m_cur;
            m_cur = next;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
};

static __forceinline const hkcdVertex* AllocScaledVerts(const hknpShapeQueryInfo& info, const hkcdVertex* verts, int numVerts)
{
    hkLifoAccess* lifo = static_cast<hkLifoAccess*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkcdVertex* scaled = static_cast<hkcdVertex*>(lifo->alloc128(numBytes));
    for (int i = 0; i < numVerts; i++) {
        const hkcdVertex& src = verts[i];
        hkcdVertex& dst = scaled[i];
        hkVector4f v;
        v.setAddMul(info.m_shapeScaleOffset, info.m_shapeScale, src);
        dst.setXYZ_W(v, src);
    }
    return scaled;
}

static __forceinline void FreeScaledVerts(const hkcdVertex* verts, int numVerts)
{
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    lifo->fastBlockFree(const_cast<hkcdVertex*>(verts), numBytes);
}

extern "C" const hkVector4f g_vectorfConstants_2_m128_f32_0;
extern "C" const hkVector4f g_vectorfConstants_38_m128_f32_0;
extern "C" const hkVector4f g_vectorfConstants_3_m128_f32_0;
extern "C" const hkVector4f g_vectorfConstants_33_m128_f32_0;
extern "C" const float real_3fb33333;

extern "C" const __m128 hkMath_hkSse_floatThree;
extern "C" const __m128 hkMath_hkSse_floatHalf;

static __forceinline void Dot3_3vs3(const hkVector4f& a0, const hkVector4f& b0, const hkVector4f& a1, const hkVector4f& b1,
                                    const hkVector4f& a2, const hkVector4f& b2, hkVector4f& dotsOut)
{
    hkVector4f c0; c0.setMul(a0, b0);
    hkVector4f c1; c1.setMul(a1, b1);
    hkVector4f c2; c2.setMul(a2, b2);
    {
        const __m128 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
        const __m128 tmp2 = _mm_unpackhi_ps(c0.m_quad, c1.m_quad);
        c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
        c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
        c2.m_quad = _mm_shuffle_ps(tmp2, c2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
    }
    hkVector4f s; s.setAdd(c0, c1);
    dotsOut.setAdd(s, c2);
}

struct hknpCollisionQueryContext;

namespace anon {
namespace hknpClosestPointFuncs {

// src: PC_PDB_2019 0x1409e0660
void convexVsConvex(hknpCollisionQueryContext* queryContext,
                    const hknpClosestPointsQuery& query,
                    const hknpShapeQueryInfo& queryShapeInfo,
                    const hknpShape* targetShape,
                    const hknpQueryFilterData& targetShapeFilterData,
                    const hknpShapeQueryInfo& targetShapeInfo,
                    const hkTransformf& queryToTarget,
                    bool queryAndTargetSwapped,
                    hknpCollisionQueryCollector* collector)
{
    const hknpConvexShape* convexA = query.m_shape->asConvexShape();
    const hknpConvexShape* convexB = targetShape->asConvexShape();
    const hkcdVertex* vertsA = convexA->m_vertices.begin();
    const hkcdVertex* vertsB = convexB->m_vertices.begin();
    int numA = convexA->m_vertices.m_size;
    int numB = convexB->m_vertices.m_size;

    if (queryShapeInfo.m_shapeIsScaled) {
        vertsA = AllocScaledVerts(queryShapeInfo, vertsA, numA);
    }
    if (targetShapeInfo.m_shapeIsScaled) {
        vertsB = AllocScaledVerts(targetShapeInfo, vertsB, numB);
    }

    const float radiusB = targetShapeInfo.m_shapeConvexRadius;
    const float radiusA = queryShapeInfo.m_shapeConvexRadius;
    hkSimdFloat32 maxDistance = collector->m_earlyOutThreshold;
    hkSimdFloat32 rB; rB.setFromFloat(radiusB);
    hkSimdFloat32 rA; rA.setFromFloat(radiusA);
    hkSimdFloat32 radiusSum; radiusSum.setAdd(rA, rB);

    hkVector4f hitNormal; hitNormal.setZero();
    hkVector4f hitPoint; hitPoint.setZero();
    bool hit;

    if (numA == 1 && numB == 3) {
        hkVector4f p; p._setTransformedPos(queryToTarget, vertsA[0]);
        hkVector4f lo; lo.setXYZ_W(g_vectorfConstants_2_m128_f32_0, g_vectorfConstants_38_m128_f32_0);
        hkVector4f hi; hi.setXYZ_W(g_vectorfConstants_3_m128_f32_0, g_vectorfConstants_33_m128_f32_0);
        hkVector4f e0; e0.setSub(vertsB[1], vertsB[0]);
        hkVector4f e1; e1.setSub(vertsB[2], vertsB[1]);
        hkVector4f e2; e2.setSub(vertsB[0], vertsB[2]);
        hkVector4f d0; d0.setSub(p, vertsB[0]);
        hkVector4f d1; d1.setSub(p, vertsB[1]);
        hkVector4f d2; d2.setSub(p, vertsB[2]);
        hkVector4f n; n.setCross(e0, e1);
        hkVector4f c0; c0.setCross(e0, d0);
        hkVector4f c1; c1.setCross(e1, d1);
        hkVector4f c2; c2.setCross(e2, d2);

        hkVector4f dots;
        Dot3_3vs3(c0, n, c1, n, c2, n, dots);

        hkVector4f closest;
        if (lo.less(dots).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
            hkSimdFloat32 nn = n.dot<3>(n);
            hkSimdFloat32 nd = n.dot<3>(d0);
            hkSimdFloat32 t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(nd, nn);
            closest.setSubMul(p, n, t);
        } else {
            hkVector4f lens; Dot3_3vs3(e0, e0, e1, e1, e2, e2, lens);
            hkVector4f proj; Dot3_3vs3(d0, e0, d1, e1, d2, e2, proj);
            hkVector4f t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(proj, lens);
            t.setClamped(t, lo, hi);

            hkVector4f ty; ty.setBroadcast<1>(t);
            hkVector4f q1; q1.setSubMul(d1, ty, e1);
            hkVector4f tz; tz.setBroadcast<2>(t);
            hkVector4f tx; tx.setBroadcast<0>(t);
            hkVector4f q2; q2.setSubMul(d2, tz, e2);
            hkVector4f q0; q0.setSubMul(d0, tx, e0);

            q0.setSelect(q1.dot<3>(q1).greater(q0.dot<3>(q0)), q0, q1);
            q0.setSelect(q0.dot<3>(q0).less(q2.dot<3>(q2)), q0, q2);
            closest.setSub(p, q0);
        }

        p.sub(closest);
        hkSimdFloat32 lenSq = p.dot<3>(p);
        hkSimdFloat32 invLen;
        {
            const __m128 equalsZero = _mm_cmple_ps(lenSq.m_real, _mm_setzero_ps());
            hkSimdFloat32 selfNonZero = lenSq;
            hkSimdReal_AdvancedInterface::avoidDivideByZeroInDebug<HK_ACC_23_BIT>(equalsZero, selfNonZero.m_real);
            const __m128 e = _mm_rsqrt_ps(selfNonZero.m_real);
            const __m128 he = _mm_mul_ps(hkMath_hkSse_floatHalf, e);
            const __m128 ree = _mm_mul_ps(_mm_mul_ps(selfNonZero.m_real, e), e);
            invLen.m_real = _mm_andnot_ps(equalsZero, _mm_mul_ps(he, _mm_sub_ps(hkMath_hkSse_floatThree, ree)));
        }
        p.mul(invLen);
        hkSimdFloat32 distance;
        distance.m_real = _mm_sub_ps(_mm_mul_ps(invLen.m_real, lenSq.m_real), radiusSum.m_real);
        if (distance.isLess(maxDistance)) {
            hitPoint.setAddMul(closest, p, rB);
            hitNormal = p;
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    } else {
        hkcdGsk::GetClosestPointInput input;
        input.m_terminationGrowthRate = real_3fb33333;
        input.m_coreCollisionTolerance.m_real = g_vectorfConstants_33_m128_f32_0.m_quad;
        input.m_handlePenetration = 1;
        hkcdGsk::Cache cache;
        cache.initEmpty();
        input.m_aTb = queryToTarget;
        hkcdGsk::GetClosestPointOutput output;
        int status = hkcdGsk::getClosestPoint(vertsB, numB, vertsA, numA, input, &cache, output);
        hkSimdFloat32 distance; distance.setSub(output.m_distance, radiusSum);
        if (status <= 4 && distance.isLess(maxDistance)) {
            hitPoint.setSubMul(output.m_pointAinA, output.m_normalInA, rB);
            hitNormal.setNeg<4>(output.m_normalInA);
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    }

    if (targetShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsB, numB);
    }
    if (queryShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsA, numA);
    }

    if (hit) {
        hknpCollisionResult result;
        result.m_fraction = maxDistance.getReal();
        result.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld.val(), hitPoint);
        result.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), hitNormal);

        const hknpBody* bodyA = queryShapeInfo.m_body;
        result.m_queryBodyInfo.m_bodyId = bodyA ? bodyA->m_id : hknpBodyId::invalid();
        result.m_queryBodyInfo.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        result.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
        result.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
        result.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;

        const hknpBody* bodyB = targetShapeInfo.m_body;
        result.m_hitBodyInfo.m_bodyId = bodyB ? bodyB->m_id : hknpBodyId::invalid();
        result.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
        result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
        result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;

        collector->addHit(result);
    }
}

} // namespace hknpClosestPointFuncs
} // namespace anon
}   // namespace ns_hknpClosestPointFuncs_convexVsConvex_ViewCaster

// @f4 0x1409e10c0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:588
namespace ns_hknpClosestPointFuncs_externMeshVsShape_ViewCaster {
class hknpCollisionQueryCollector;
// The masks that keep the leading bits of a key, indexed by the bits in use.
extern unsigned int hknpShapeKeyPath_usedBitsMaskTable[];

// A sub-shape key and the number of bits it uses so far.
struct hknpShapeKeyPath
{
    // Appends a child index in the next numBits bits; the unused low bits stay set.
    void Append(int index, int numBits)
    {
        int newSize = size + numBits;
        key = (key & hknpShapeKeyPath_usedBitsMaskTable[size]) | (((index + 1) << (sizeof(key) * 8 - newSize)) - 1);
        size += numBits;
    }

    unsigned int key;           // 0x00
    int size;                   // 0x04
};

// The query being run (0x38 bytes).
class hknpCollisionFilter;
class hknpShape;
class hknpBody;
struct hknpClosestPointsQuery
{
    hknpCollisionFilter* unk00;                // 0x00
    void* unk08;                // 0x08
    void* unk10;                // 0x10
    void* unk18;                // 0x18
    void* shape;                // 0x20
    void* unk28;                // 0x28
    hknpBody* unk30;                // 0x30
};

// The per-shape context of the query (0x60 bytes).
class hkTransformf;
class hknpShapeKeyMask;
struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
        : unk00(other.unk00), unk08(other.unk08), unk10(other.unk10), path(other.path), unk20(other.unk20),
          unk34(other.unk34), unk38(other.unk38), unk40(other.unk40), unk50(other.unk50)
    {
        unk28 = 0;
        unk30 = other.unk30;
    }

    hknpBody* unk00;                // 0x00
    hknpShape* unk08;                // 0x08
    hknpShape* unk10;                // 0x10
    hknpShapeKeyPath path;     // 0x18
    hkTransformf* unk20;                // 0x20
    hknpShapeKeyMask* unk28;                // 0x28
    int unk30;                  // 0x30
    int unk34;                  // 0x34
    int unk38;                  // 0x38
    __m128 unk40;               // 0x40
    __m128 unk50;               // 0x50
};

void hknpTriangleShape_setVertices(ChildShape* child, ChildData* data, ChildData* out0,
                   ChildData* out1);
void hknpCollisionQueryDispatcherBase_getClosestPoints(void* dispatcher, Walker* walker, hknpClosestPointsQuery* query, hknpShapeQueryInfo* context,
                   const Filter* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9);

void hknpClosestPointFuncs_externMeshVsShape_ViewCaster(Walker* queryContext, const hknpClosestPointsQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
                   const Filter* targetShape, void* targetShapeFilterData, void* targetShapeInfo, void* queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    Shape* shape = (Shape*)query.shape;
    ChildCollection* children = shape->children;
    for (int i = 0; i < children->GetCount(); ++i)
    {
        ChildData triangleVertices;
        children->GetChild(i, &triangleVertices);
        ChildShape* child = queryContext->childShape;
        ChildBounds bounds;
        hknpTriangleShape_setVertices(child, &triangleVertices, &bounds.lower, &bounds.upper);
        child->filterInfo = targetShape->filterInfo;

        hknpShapeQueryInfo triangleShapeInfo(queryShapeInfo);
        triangleShapeInfo.path.Append(i, shape->keyBits);

        hknpClosestPointsQuery childQuery = query;
        childQuery.shape = child;

        if (queryContext->listener)
        {
            unsigned short childKey = children->GetChildKey(i);
            queryContext->listener->OnChild(childKey, 4, queryShapeInfo.unk00, queryShapeInfo.unk08, shape, triangleShapeInfo.path.key, child,
                                      &childQuery.unk08);
        }
        hknpCollisionQueryDispatcherBase_getClosestPoints(queryContext->dispatcher, queryContext, &childQuery, &triangleShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
    }
}
}   // namespace ns_hknpClosestPointFuncs_externMeshVsShape_ViewCaster

// @f4 0x1409e1300  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:635
namespace ns_hknpClosestPointFuncs_compoundVsShape_ViewCaster {
class hknpCollisionQueryCollector;
// stand-in: hkVector4 (Havok SIMD vector)
struct hkVector4 {
    hkVector4() {}
    hkVector4(const hkVector4& v) { m_quad = v.m_quad; }
    void operator=(const hkVector4& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

// stand-in: hkTransform (rotation columns, then the translation)
struct hkTransformf {
    // sets this to the transform from the query space into the instance space (not bound yet)
    void hkTransformf_setMul(const hkTransformf& a, const hkTransformf& b);

    hkVector4 m_col[4];
};

// aTc = aTb * bTc
inline void SetMul(hkTransformf& out, const hkTransformf& aTb, const hkTransformf& bTc)
{
    const __m128 c0 = aTb.m_col[0].m_quad;
    const __m128 c1 = aTb.m_col[1].m_quad;
    const __m128 c2 = aTb.m_col[2].m_quad;
    for (int i = 3; i >= 0; i--) {
        const hkVector4& b = bTc.m_col[i];
        const __m128 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
        out.m_col[i].m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(c0, b0), _mm_mul_ps(c1, b1)), _mm_mul_ps(c2, b2));
    }
    out.m_col[3].m_quad = _mm_add_ps(out.m_col[3].m_quad, aTb.m_col[3].m_quad);
}

extern const hkVector4 g_vectorfConstants_3_m128_f32_0;   // (1, 1, 1, 1)
extern const hkVector4 g_vectorfConstants_35_m128_f32_0;   // the scale tolerance
extern const uint32_t hknpShapeKeyPath_usedBitsMaskTable[];  // key masks by the number of bits used

// stand-in: hknpShape
struct hknpShape {
    uint8_t pad00[0x12];
    uint8_t m_numShapeKeyBits;          // 12
    uint8_t pad13;
    float m_convexRadius;               // 14
};

// stand-in: hknpShapeInstance (0x80 bytes)
struct hknpShapeInstance {
    hkTransformf m_transform;            // 00 (w of the first column holds flags)
    hkVector4 m_scale;                  // 40
    const hknpShape* m_shape;           // 50
    uint16_t m_shapeTag;                // 58
    uint8_t pad5a[0x60 - 0x5a];
    uint8_t m_isFree;                   // 60
    uint8_t pad61[0x80 - 0x61];
};

// stand-in: hknpStaticCompoundShape
struct hknpStaticCompoundShape : hknpShape {
    uint8_t pad18[0x60 - 0x18];
    // walks the instances in use (free slots are skipped)
    struct Iterator {
        Iterator(const hknpStaticCompoundShape& shape) : m_shape(shape), m_index(-1) { next(); }
        void next()
        {
            while (++m_index < m_shape.m_instanceCount) {
                if (!m_shape.m_instances[(int16_t)m_index].m_isFree)
                    return;
            }
            m_index = -1;
        }
        bool isValid() const { return m_index != -1; }
        int16_t getIndex() const { return (int16_t)m_index; }

        const hknpStaticCompoundShape& m_shape;
        int m_index;
    };

    hknpShapeInstance* m_instances;     // 60
    int m_instanceCount;                // 68
};

// stand-in: the shape key path of a query
struct hknpShapeKeyPath {
    // appends the key of a child to the path
    void appendSubKey(uint32_t subKey, uint8_t numBits)
    {
        const int newSize = m_size + numBits;
        m_key = (((subKey + 1) << (sizeof(m_key) * 8 - newSize)) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]);
        m_size += numBits;
    }

    uint32_t m_key;
    int m_size;
};


// stand-in: hknpShapeQueryInfo
struct hknpShapeQueryInfo {
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeAabb = other.m_shapeAabb;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeHasFlippedFaces = other.m_shapeHasFlippedFaces;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

    hkPadSpu<const void*> m_body;                 // 00
    hkPadSpu<const hknpShape*> m_rootShape;       // 08
    hkPadSpu<const hknpShape*> m_parentShape;     // 10
    hknpShapeKeyPath m_shapeKeyPath;    // 18
    hkPadSpu<const hkTransformf*> m_shapeToWorld;  // 20
    hkPadSpu<const void*> m_shapeAabb;            // 28
    hkPadSpu<float> m_shapeConvexRadius;          // 30
    hkPadSpu<int> m_shapeIsScaled;                // 34
    hkPadSpu<int> m_shapeHasFlippedFaces;         // 38
    hkVector4 m_shapeScale;             // 40
    hkVector4 m_shapeScaleOffset;       // 50
};


struct hknpClosestPointsQuery {
    uint64_t m_filter;                       // 00
    hknpQueryFilterData m_filterData;   // 08
    uint64_t q18;                       // 18
    const hknpShape* m_shape;           // 20
    uint64_t q28;                       // 28
    uint64_t m_body;                       // 30
};

// stand-in: hknpShapeTagCodec
struct hknpShapeTagCodec {
    virtual void vf00();
    virtual void vf08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void overrideInitialFilterData();
    virtual void decode(uint16_t shapeTag, int context, const void* body, const hknpShape* rootShape,
        const hknpShape* parentShape, uint32_t shapeKey, const hknpShape* shape, hknpQueryFilterData* filterData);
};

struct hknpCollisionQueryContext;

// stand-in: the dispatcher of shape queries
struct hknpCollisionQueryDispatcher {
    // runs the query against a shape (not bound yet)
    void hknpCollisionQueryDispatcherBase_getClosestPoints(hknpCollisionQueryContext* context, const hknpClosestPointsQuery& target, const hknpShapeQueryInfo& targetInfo,
        const void* query, const void* queryInfo, const void* queryFilterData, const hkTransformf& queryToTarget,
        bool swapped, void* collector);
};

struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcher* m_dispatcher;     // 00
    hknpShapeTagCodec* m_shapeTagCodec;             // 08
};

// src: reasoned name (Havok hknp: the shape query of a static compound shape, run against every instance in use)
void hknpClosestPointFuncs_compoundVsShape_ViewCaster(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape, const void* targetShapeFilterData, const void* targetShapeInfo, const hkTransformf& queryToTarget, bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    const hknpStaticCompoundShape* shape = (const hknpStaticCompoundShape*)query.m_shape;
    for (hknpStaticCompoundShape::Iterator iter(*shape); iter.isValid(); iter.next()) {
        const hknpShapeInstance& instance = shape->m_instances[iter.getIndex()];

        hkTransformf queryChildToTarget;
        queryChildToTarget.hkTransformf_setMul(queryToTarget, instance.m_transform);

        hkTransformf queryChildToWorld;
        SetMul(queryChildToWorld, *queryShapeInfo.m_shapeToWorld, instance.m_transform);

        const hknpShape* childShape = instance.m_shape;
        hknpShapeQueryInfo instanceShapeInfo = queryShapeInfo;
        instanceShapeInfo.m_shapeKeyPath.appendSubKey(iter.getIndex(), shape->m_numShapeKeyBits);
        instanceShapeInfo.m_shapeToWorld = &queryChildToWorld;
        instanceShapeInfo.m_shapeAabb = 0;
        instanceShapeInfo.m_shapeConvexRadius = childShape->m_convexRadius;

        __m128 scale = instance.m_scale.m_quad;
        __m128 diff = _mm_sub_ps(scale, g_vectorfConstants_3_m128_f32_0.m_quad);
        diff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(diff), 1), 1));
        if ((_mm_movemask_ps(_mm_cmple_ps(diff, g_vectorfConstants_35_m128_f32_0.m_quad)) & 7) != 7) {
            instanceShapeInfo.m_shapeIsScaled = 1;
            instanceShapeInfo.m_shapeHasFlippedFaces = ~(instance.m_transform.m_col[0].m_quad.m128_u32[3] >> 5) & 1;
            instanceShapeInfo.m_shapeScale.m_quad = scale;
            instanceShapeInfo.m_shapeScaleOffset.m_quad = _mm_setzero_ps();
        }

        hknpClosestPointsQuery childQuery = query;
        childQuery.m_shape = childShape;
        if (queryContext->m_shapeTagCodec)
            queryContext->m_shapeTagCodec->decode(instance.m_shapeTag, 4, queryShapeInfo.m_body, queryShapeInfo.m_rootShape, shape,
                instanceShapeInfo.m_shapeKeyPath.m_key, childShape, &childQuery.m_filterData);

        queryContext->m_dispatcher->hknpCollisionQueryDispatcherBase_getClosestPoints(queryContext, childQuery, instanceShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo,
            queryChildToTarget, queryAndTargetSwapped, collector);
    }
}
}   // namespace ns_hknpClosestPointFuncs_compoundVsShape_ViewCaster

// @f4 0x1409e1640  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:694
namespace ns_hknpClosestPointFuncs_compoundVsCompound_ViewCaster {
struct hknpCollisionQueryContext;
void hknpClosestPointFuncs_getClosestPointsFlipped_ViewCaster(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);
void hknpClosestPointFuncs_compoundVsShape_ViewCaster(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);

void hknpClosestPointFuncs_compoundVsCompound_ViewCaster(hknpCollisionQueryContext* queryContext, DispatchSource* query, void* queryShapeInfo, DispatchField* targetShape, uint64_t targetShapeFilterData, uint64_t targetShapeInfo, uint64_t queryToTarget, bool queryAndTargetSwapped, uint64_t collector)
{
    if (query->unknown020->unknown012 > targetShape->unknown012)
        hknpClosestPointFuncs_getClosestPointsFlipped_ViewCaster(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
    else
        hknpClosestPointFuncs_compoundVsShape_ViewCaster(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}
}   // namespace ns_hknpClosestPointFuncs_compoundVsCompound_ViewCaster

// @f4 0x1409e16b0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:785
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCastShapeFuncs_castShapeConvex_ViewCaster {
#define HK_DISABLE_MATH_CONSTRUCTORS

typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;

struct hknpQueryFilterData {
    hknpMaterialId m_materialId;             // 0x00
    hkUint16 m_pad02;                        // 0x02
    hkUint32 m_collisionFilterInfo;          // 0x04
    hkUint64 m_userData;                     // 0x08
};

struct hknpCollisionQuery {
    const class hknpCollisionFilter* m_filter; // 0x00
    hknpQueryFilterData m_filterData;          // 0x08
    hkUint8 m_levelOfDetail;                   // 0x18
    hkUint8 m_pad19[7];                        // 0x19
};

struct hknpShapeKeyPath {
    hkUint32 m_key;  // 0x00
    hkInt32 m_size;  // 0x04
};

class hknpBody {
public:
    hkTransformf m_transform;                 // 0x00
    hkUint32 m_flags;                         // 0x40
    hkUint32 m_collisionFilterInfo;           // 0x44
    const class hknpShape* m_shape;           // 0x48
    hkUint8 m_aabb[16];                       // 0x50
    hknpBodyId m_id;                          // 0x60
    __forceinline hknpBodyId getId() const { return m_id; }
    hkUint8 m_pad64[0x2c];                    // 0x64
};

class hkcdVertex : public hkVector4f {
};

struct hkRelArrayHeader {
    hkUint16 m_size;
    hkUint16 m_offset;
    __forceinline const hkcdVertex* begin() const {
        return reinterpret_cast<const hkcdVertex*>(
            reinterpret_cast<const char*>(this) + m_offset);
    }
};

class hknpConvexShape {
public:
    hkUint8 m_pad00[0x14];                    // 0x00
    hkFloat32 m_convexRadius;                 // 0x14
    hkUint8 m_pad18[0x18];                    // 0x18
    union {
        struct {
            hkUint16 m_numVertices;                   // 0x30
            hkUint16 m_verticesOffset;                // 0x32
        };
        hkRelArrayHeader m_vertices;
    };

    __forceinline const hkcdVertex* getVertices() const {
        return m_vertices.begin();
    }
};

struct hknpShapeCastQuery : public hknpCollisionQuery {
    const hknpConvexShape* m_shape;           // 0x20
    hkUint8 m_pad28[0x18];                    // 0x28
    hkVector4f m_ray;                         // 0x40
    hkUint8 m_pad50[0x10];                    // 0x50
    hkFloat32 m_maxExtraPenetration;          // 0x60
    hkFloat32 m_startFraction;                // 0x64
    hkFloat32 m_accuracy;                     // 0x68
};

class hknpShapeKeyMask;
struct hknpShapeQueryInfo {
    const hknpBody* m_body;                   // 0x00
    const class hknpShape* m_rootShape;       // 0x08
    const class hknpShape* m_parentShape;     // 0x10
    hknpShapeKeyPath m_shapeKeyPath;          // 0x18
    const hkTransformf* m_shapeToWorld;       // 0x20
    const hknpShapeKeyMask* m_scalingInternals;           // 0x28
    hkFloat32 m_scaledRadius;                 // 0x30
    hkBool32 m_isScaled;                      // 0x34
    hkUint64 m_pad38;                         // 0x38
    hkVector4f m_scale;                       // 0x40
    hkVector4f m_offset;                      // 0x50
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;                  // 0x00
        hknpMaterialId m_shapeMaterialId;     // 0x04
        hkUint16 m_pad06;                     // 0x06
        hkUint32 m_shapeKey;                  // 0x08
        hkUint32 m_shapeCollisionFilterInfo;  // 0x0c
        hkUint64 m_shapeUserData;             // 0x10

        __forceinline BodyInfo()
            : m_bodyId(0x7fffffff)
            , m_shapeKey(0xffffffffU)
        {
            m_shapeMaterialId = hknpMaterialId(0xffff);
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };

    hkVector4f m_position;                    // 0x00
    hkVector4f m_normal;                      // 0x10
    hkFloat32 m_fraction;                     // 0x20
    hkUint32 m_pad24;                         // 0x24
    BodyInfo m_queryBodyInfo;                 // 0x28
    BodyInfo m_hitBodyInfo;                   // 0x40
    hkUint64 m_queryType;                     // 0x58

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.402820018375656e38f;
    }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset() = 0;                                  // 0x10
    virtual void addHit(const hknpCollisionResult& hit) = 0;   // 0x18
    virtual bool hasHit() const = 0;                           // 0x20
    virtual int getNumHits() const = 0;                        // 0x28
    virtual const hknpCollisionResult* getHits() const = 0;    // 0x30

    hkInt32 m_numHits;                        // 0x08
    hkSimdFloat32 m_earlyOutThreshold;        // 0x10
};

namespace hkcdGsk {
    enum GetClosestPointStatus {
        GET_CLOSEST_POINT_STATUS_OK = 0
    };

    struct GetClosestPointInput {
        hkTransformf m_aTb;                   // 0x00
        hkUint32 m_enableGjk;                 // 0x40
        hkUint32 m_pad44[3];                  // 0x44
        hkSimdFloat32 m_maxDistance;          // 0x50
        hkFloat32 m_tolerance;                // 0x60
        hkUint32 m_pad64[3];                  // 0x64
    };

    struct Cache {
        hkUint8 m_data[4];                    // 0x00
        hkUint8 m_gskFlags;                   // 0x04
    };

    struct GetClosestPointOutput {
        hkSimdFloat32 m_distance;             // 0x00
        hkVector4f m_normalInA;               // 0x10
        hkVector4f m_closestPointOnA;         // 0x20
    };

    GetClosestPointStatus __cdecl getClosestPoint(
        const hkcdVertex* vertsA,
        int numVertsA,
        const hkcdVertex* vertsB,
        int numVertsB,
        const GetClosestPointInput& input,
        Cache* __restrict cache,
        GetClosestPointOutput& output);
}

class hknpCollisionQueryContext;

extern "C" {
    extern const __m128 hkMath_hkSse_floatThree;
    extern const __m128 hkMath_hkSse_floatHalf;
}
static __forceinline __m128 quadRsqrt23(const __m128& r)
{
    const __m128 e = _mm_rsqrt_ps(r);
    const __m128 he = _mm_mul_ps(e, *&hkMath_hkSse_floatHalf);
    const __m128 ree = _mm_mul_ps(_mm_mul_ps(r, e), e);
    return _mm_mul_ps(he, _mm_sub_ps(*&hkMath_hkSse_floatThree, ree));
}

static __forceinline hkSimdFloat32 rsqrt23SetZero(const hkSimdFloat32& r)
{
    const __m128 equalsZero = _mm_cmple_ps(r.m_real, _mm_setzero_ps());
    hkSimdFloat32 rNonZero = r;
    const __m128 e = quadRsqrt23(rNonZero.m_real);
    hkSimdFloat32 out; out.m_real = _mm_andnot_ps(equalsZero, e);
    return out;
}

static __forceinline void setDiv12ZeroP_B(hkSimdFloat32& self, hkSimdFloat32Parameter a, hkSimdFloat32Parameter b, hkSimdFloat32Parameter z) {
    hkSimdFloat32 bNonZero = b;
    const hkSingleFloat32 equalsZero = _mm_cmpeq_ps(bNonZero.m_real, z.m_real);
    hkSingleFloat32 e;
    hkSimdReal_AdvancedInterface::unrollf_setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>::apply(e, a, bNonZero);
    self.m_real = _mm_andnot_ps(equalsZero, e);
}
static __forceinline void setDiv12ZeroP_B(hkVector4f& self, hkVector4fParameter a, hkVector4fParameter b, hkSimdFloat32Parameter z) {
    hkVector4f bNonZero = b;
    const hkQuadFloat32 equalsZero = _mm_cmpeq_ps(bNonZero.m_quad, z.m_real);
    hkQuadFloat32 e;
    hkVector4_AdvancedInterface::unrollf_setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>::apply(e, a, bNonZero);
    self.m_quad = _mm_andnot_ps(equalsZero, e);
}
static __forceinline void setDiv12ZeroP(hkSimdFloat32& self, hkSimdFloat32Parameter a, hkSimdFloat32Parameter b, hkSimdFloat32Parameter z) {
    const hkSingleFloat32 equalsZero = _mm_cmpeq_ps(b.m_real, z.m_real);
    hkSimdFloat32 bNonZero = b;
    hkSingleFloat32 e;
    hkSimdReal_AdvancedInterface::unrollf_setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>::apply(e, a, bNonZero);
    self.m_real = _mm_andnot_ps(equalsZero, e);
}
static __forceinline void setDiv12ZeroP(hkVector4f& self, hkVector4fParameter a, hkVector4fParameter b, hkSimdFloat32Parameter z) {
    const hkQuadFloat32 equalsZero = _mm_cmpeq_ps(b.m_quad, z.m_real);
    hkVector4f bNonZero = b;
    hkQuadFloat32 e;
    hkVector4_AdvancedInterface::unrollf_setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>::apply(e, a, bNonZero);
    self.m_quad = _mm_andnot_ps(equalsZero, e);
}
static __forceinline void closestPointOnTriangleRef(
    const hkVector4f& p,
    const hkcdVertex* targetVerts,
    hkVector4f& closestPoint,
    hkSimdFloat32Parameter zeroParam)
{
    hkVector4f zeroVec;
    zeroVec.setXYZ_W(
        hkVector4f::getConstant<HK_QUADREAL_0>(),
        hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>());
    hkVector4f oneVec;
    oneVec.setXYZ_W(
        hkVector4f::getConstant<HK_QUADREAL_1>(),
        hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());

    const hkVector4f v0 = targetVerts[0];
    const hkVector4f v1 = targetVerts[1];
    const hkVector4f v2 = targetVerts[2];

    hkVector4f e01; e01.setSub(v1, v0);
    hkVector4f e12; e12.setSub(v2, v1);
    hkVector4f e20; e20.setSub(v0, v2);
    hkVector4f p0; p0.setSub(p, v0);
    hkVector4f p2; p2.setSub(p, v2);
    hkVector4f p1; p1.setSub(p, v1);

    hkVector4f n; n.setCross(e01, e12);
    hkVector4f c0; c0.setCross(e01, p0);
    hkVector4f c1; c1.setCross(e12, p1);
    hkVector4f c2; c2.setCross(e20, p2);

    hkVector4f dots;
    hkVector4fUtil::dot3_3vs3(c0, n, c1, n, c2, n, dots);

    if (dots.greater(zeroVec).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
        const hkSimdFloat32 nLenSq = n.lengthSquared<3>();
        const hkSimdFloat32 nDotP0 = n.dot<3>(p0);
        hkSimdFloat32 d;
        setDiv12ZeroP_B(d, nDotP0, nLenSq, zeroParam);
        closestPoint.setSubMul(p, n, d);
    } else {
        hkVector4f edgeLenSq;
        hkVector4fUtil::dot3_3vs3(e01, e01, e12, e12, e20, e20, edgeLenSq);
        hkVector4f edgeDots;
        hkVector4fUtil::dot3_3vs3(p0, e01, p1, e12, p2, e20, edgeDots);

        hkVector4f t;
        setDiv12ZeroP_B(t, edgeDots, edgeLenSq, zeroParam);
        hkVector4fComparison cmp = t.less(oneVec);
        t.setSelect(cmp, t, oneVec);
        t.setMax(zeroVec, t);

        hkVector4f d1; d1.setSubMul(p1, e12, t.getComponent<1>());
        hkVector4f d2; d2.setSubMul(p2, e20, t.getComponent<2>());
        hkVector4f d0; d0.setSubMul(p0, e01, t.getComponent<0>());

        const hkSimdFloat32 len0 = d0.lengthSquared<3>();
        const hkSimdFloat32 len1 = d1.lengthSquared<3>();
        hkVector4fComparison cmp01 = len0.less(len1);
        hkVector4f bestD;
        bestD.setSelect(cmp01, d0, d1);
        const hkSimdFloat32 len2 = d2.lengthSquared<3>();
        const hkSimdFloat32 lenBest = bestD.lengthSquared<3>();
        hkVector4fComparison cmp2 = lenBest.less(len2);
        bestD.setSelect(cmp2, bestD, d2);
        closestPoint.setSub(p, bestD);
    }
}

static __forceinline bool sphereVsTriangleStep(
    const hkTransformf& curBToA,
    const hkcdVertex* queryVerts,
    const hkcdVertex* targetVerts,
    const hkSimdFloat32& zero,
    const hkSimdFloat32& combinedRadius,
    const hkSimdFloat32& radB,
    hkSimdFloat32& bestFrac,
    hkVector4f& hitPos,
    hkVector4f& hitNormal)
{
    hkVector4f b0; b0.setMul(curBToA.getColumn<0>(), queryVerts[0].getComponent<0>());
    hkVector4f b1; b1.setMul(curBToA.getColumn<1>(), queryVerts[0].getComponent<1>());
    hkVector4f b2; b2.setMul(curBToA.getColumn<2>(), queryVerts[0].getComponent<2>());
    hkVector4f p;
    p.setAdd(b0, b1);
    p.add(b2);
    p.add(curBToA.getTranslation());
    hkVector4f closestPoint;
    closestPointOnTriangleRef(p, targetVerts, closestPoint, zero);
    hkVector4f normalInA;
    normalInA.setSub(p, closestPoint);
    const hkSimdFloat32 len2 = normalInA.lengthSquared<3>();
    const hkSimdFloat32 lenInv = rsqrt23SetZero(len2);
    normalInA.mul(lenInv);
    const hkSimdFloat32 rawDist = len2 * lenInv;
    hkSimdFloat32 dist;
    dist.setSub(rawDist, combinedRadius);
    if (dist >= bestFrac) {
        return false;
    }
    hitPos.setAddMul(closestPoint, normalInA, radB);
    hitNormal = normalInA;
    bestFrac = dist;
    return true;
}

static __forceinline void loadBothRadiiSwapOrder(
    hkFloat32 t, hkFloat32 q,
    hkSimdFloat32& combined, hkSimdFloat32& radB)
{
    __m128 tb = _mm_load_ss(&t);
    __m128 qa = _mm_load_ss(&q);
    qa = _mm_shuffle_ps(qa, qa, 0);
    tb = _mm_shuffle_ps(tb, tb, 0);
    radB.m_real = tb;
    combined.m_real = _mm_add_ps(qa, tb);
}

static __forceinline hkSimdFloat32 byvalFromFloat(hkFloat32 val)
{
    return hkSimdFloat32::fromFloat(val);
}

static __forceinline hkSimdFloat32 simdFromFloatVal(hkFloat32 val)
{
    hkSimdFloat32 r;
    r.m_real = _mm_set1_ps(val);
    return r;
}

static __forceinline const hkcdVertex* scaleVerticesPtr(
    const hkcdVertex* srcVerts,
    int numVerts,
    const hknpShapeQueryInfo& info)
{
    hkcdVertex* dst = hkAllocateStack<hkcdVertex>(numVerts);
    const hkcdVertex* src = srcVerts;
    hkInt64 n = numVerts;
    if (numVerts > 0) {
        hkInt64 diff = reinterpret_cast<const char*>(dst) - reinterpret_cast<const char*>(src);
        do {
            const __m128 sc = _mm_load_ps(reinterpret_cast<const float*>(&info.m_scale));
            const hkcdVertex cur = *src;
            hkVector4f v;
            v.m_quad = _mm_mul_ps(sc, cur.m_quad);
            v.add(info.m_offset);
            reinterpret_cast<hkcdVertex*>(const_cast<char*>(reinterpret_cast<const char*>(src) + diff))->setXYZ_W(v, cur);
            ++src;
            --n;
        } while (n != 0);
    }
    return dst;
}

static __forceinline void freeScaledVertices(
    const hkcdVertex* verts,
    int numVerts,
    const hknpShapeQueryInfo& info)
{
    if (info.m_isScaled) {
        hkDeallocateStack<hkcdVertex>(const_cast<hkcdVertex*>(verts), numVerts);
    }
}

static __forceinline void fillCollisionResult(
    hknpCollisionResult& hit,
    const hkVector4f& posLocal,
    const hkVector4f& normalLocal,
    hkSimdFloat32Parameter fraction,
    const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpConvexShape* targetShape,
    const hknpQueryFilterData& targetFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    hkUint64 queryType)
{
    (void)targetShape;
    hit.m_queryType = queryType;
    hit.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld, posLocal);
    hit.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), normalLocal);
    hit.m_fraction = fraction.getReal();
    {
        const hknpBodyId& qBodyId = queryShapeInfo.m_body ? queryShapeInfo.m_body->getId() : hknpBodyId(0x7fffffff);
        hit.m_queryBodyInfo.m_bodyId = qBodyId;
    }
    hit.m_queryBodyInfo.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
    hit.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
    hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
    hit.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;
    {
        const hknpBodyId& tBodyId = targetShapeInfo.m_body ? targetShapeInfo.m_body->getId() : hknpBodyId(0x7fffffff);
        hit.m_hitBodyInfo.m_bodyId = tBodyId;
    }
    hit.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
    hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
    hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
    hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
}

// src: PC_PDB_2019 0x1409e16b0
void hknpCastShapeFuncs_castShapeConvex_ViewCaster(
    hknpCollisionQueryContext* /*queryContext*/,
    const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpConvexShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget,
    bool /*queryAndTargetSwapped*/,
    hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    bool hitFound = false;
    const hknpConvexShape* queryShape = query.m_shape;
    hkTransformf curBToA = queryToTarget;
    hkSimdFloat32 bestFrac = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    const hkcdVertex* queryVerts = queryShape->getVertices();
    int numTargetVerts = targetShape->m_numVertices;
    hkSimdFloat32 frac; frac.setZero();
    hkSimdFloat32 maxPen = byvalFromFloat(query.m_maxExtraPenetration);
    hkFloat32 targetRadius = targetShape->m_convexRadius;
    int numQueryVerts = queryShape->m_numVertices;
    hkVector4f hitNormal; hitNormal.setZero();
    hkSimdFloat32 zero; zero.setZero();
    hkFloat32 queryRadius = queryShape->m_convexRadius;
    hkVector4f hitPos; hitPos.setZero();
    const hkcdVertex* targetVerts = targetShape->getVertices();
    hkSimdFloat32 startThresh = byvalFromFloat(query.m_startFraction);
    if (queryShapeInfo.m_isScaled) {
        queryVerts = scaleVerticesPtr(queryVerts, numQueryVerts, queryShapeInfo);
        queryRadius = queryShapeInfo.m_scaledRadius;
    }
    if (targetShapeInfo.m_isScaled) {
        targetVerts = scaleVerticesPtr(targetVerts, numTargetVerts, targetShapeInfo);
        targetRadius = targetShapeInfo.m_scaledRadius;
    }

    int iter = 0;
    hkSimdFloat32 radB, combinedRadius;
    loadBothRadiiSwapOrder(targetRadius, queryRadius, combinedRadius, radB);

    do {
        if (numQueryVerts == 1 && numTargetVerts == 3) {
            if (!sphereVsTriangleStep(curBToA, queryVerts, targetVerts, zero, combinedRadius, radB, bestFrac, hitPos, hitNormal)) {
                break;
            }
        } else {
            hkcdGsk::GetClosestPointInput input;
            input.m_maxDistance = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
            input.m_aTb = curBToA;
            input.m_enableGjk = 1;
            input.m_tolerance = 1.4f;

            hkcdGsk::Cache cache;
            *reinterpret_cast<hkUint32*>(cache.m_data) = 0;
            cache.m_gskFlags = 0x41;

            hkcdGsk::GetClosestPointOutput result;
            hkcdGsk::GetClosestPointStatus st = hkcdGsk::getClosestPoint(
                targetVerts, numTargetVerts,
                queryVerts, numQueryVerts,
                input, &cache, result);
            hkSimdFloat32 dist;
            dist.setSub(result.m_distance, combinedRadius);
            if (st > 4 || dist >= bestFrac) {
                break;
            }
            hitPos.setSubMul(result.m_closestPointOnA, result.m_normalInA, radB);
            hitNormal.setNeg<4>(result.m_normalInA);
            bestFrac = dist;
        }

        hkSimdFloat32 accuracy = byvalFromFloat(query.m_accuracy);
        hkSimdFloat32 distWithAcc;
        distWithAcc.setAdd(bestFrac, accuracy);

        if (iter == 0 && startCollector != 0 && bestFrac <= startThresh) {
            hknpCollisionResult hit;
            fillCollisionResult(
                hit, hitPos, hitNormal, bestFrac,
                query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, 4);
            startCollector->addHit(hit);
        }

        if (distWithAcc <= maxPen) {
            hitFound = true;
            break;
        }
        curBToA.getTranslation() = query.m_ray;
        hkSimdFloat32 proj = curBToA.getTranslation().dot3(hitNormal);
        if (proj >= zero) {
            break;
        }
        hkSimdFloat32 step;
        step.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(distWithAcc, proj);
        hkSimdFloat32 nextFrac;
        nextFrac.setSub(frac, step);
        if (nextFrac > collector->m_earlyOutThreshold) {
            break;
        }
        curBToA.getTranslation().mul(nextFrac);
        curBToA.getTranslation().add(queryToTarget.getTranslation());
        frac = nextFrac;
        ++iter;
    } while (iter < 0x100);

    freeScaledVertices(targetVerts, numTargetVerts, targetShapeInfo);
    freeScaledVertices(queryVerts, numQueryVerts, queryShapeInfo);

    if (hitFound) {
        hknpCollisionResult hit;
        fillCollisionResult(
            hit, hitPos, hitNormal, frac,
            query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, 2);
        collector->addHit(hit);
    }
}
}   // namespace ns_hknpCastShapeFuncs_castShapeConvex_ViewCaster
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1409e2290  game/ai/AIProcess.h:1380
namespace ns_ViewCaster_lambda_799fa35f_operator_call {
class VisitedItem;

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t ViewCaster_lambda_799fa35f_operator_call(VisitedItem* const& item)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(item);
    return BSContainer::Continue;
}
}   // namespace ns_ViewCaster_lambda_799fa35f_operator_call

// @f4 0x1409e22c0  game/ai/AIProcess.h:1395
namespace ns_ViewCaster_lambda_f4ea12b0_operator_call {
class VisitedItem;

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t ViewCaster_lambda_f4ea12b0_operator_call(VisitedItem* const& item)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(item);
    return BSContainer::Continue;
}
}   // namespace ns_ViewCaster_lambda_f4ea12b0_operator_call

// @f4 0x1409e2330  game/ai/ViewCaster.cpp:231
bool TESContainer_ContainerCanHoldForm(void* object);  // the test

// src: reasoned name. True when the first object passes 0x14014f2a0 and the second does not.
bool IsPreferrablePickTarget(void* first, void* second)
{
    if (TESContainer_ContainerCanHoldForm(first) && !TESContainer_ContainerCanHoldForm(second)) {
        return true;
    }
    return false;
}

// @f4 0x1409e2380  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ViewCaster_lambda_49e2f1db_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool ViewCaster_lambda_49e2f1db_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_ViewCaster_lambda_49e2f1db_operator_call

// @f4 0x1409e2400  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ViewCaster_lambda_eb40c884_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool ViewCaster_lambda_eb40c884_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_ViewCaster_lambda_eb40c884_operator_call

// @f4 0x1409e2480  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ViewCaster_lambda_c2f13101_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool ViewCaster_lambda_c2f13101_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_ViewCaster_lambda_c2f13101_operator_call

// @f4 0x1409e2510  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ViewCaster_lambda_4d2f84cf_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ViewCaster_lambda_4d2f84cf_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_ViewCaster_lambda_4d2f84cf_operator_call

// @f4 0x1409e2560  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ViewCaster_lambda_4d2f84cf_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ViewCaster_lambda_4d2f84cf_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_ViewCaster_lambda_4d2f84cf_helper_func_cdecl

// @f4 0x1409e25e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ViewCaster_lambda_add2af96_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool ViewCaster_lambda_add2af96_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ViewCaster_lambda_add2af96_operator_call

// @f4 0x1409e2600  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ViewCaster_lambda_add2af96_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool ViewCaster_lambda_add2af96_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ViewCaster_lambda_add2af96_helper_func_cdecl

// @f4 0x1409e2670  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ViewCaster_lambda_afd38710_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ViewCaster_lambda_afd38710_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_ViewCaster_lambda_afd38710_operator_call

// @f4 0x1409e26c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ViewCaster_lambda_afd38710_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ViewCaster_lambda_afd38710_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_ViewCaster_lambda_afd38710_helper_func_cdecl

// @f4 0x1409e2760  game/ai/AIProcess.h:1441
namespace ns_ViewCaster_lambda_fa875928_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int ViewCaster_lambda_fa875928_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_ViewCaster_lambda_fa875928_operator_call

// @f4 0x1409e27a0  game/ai/AIProcess.h:1453
namespace ns_ViewCaster_lambda_4cb1c43f_operator_call {
class VisitedItem;

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t ViewCaster_lambda_4cb1c43f_operator_call(VisitedItem* const* const& holder)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*holder);
    return BSContainer::Continue;
}
}   // namespace ns_ViewCaster_lambda_4cb1c43f_operator_call

// @f4 0x1409e27e0  game/ai/AIProcess.h:1441
namespace ns_ViewCaster_lambda_6ef69c79_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int ViewCaster_lambda_6ef69c79_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_ViewCaster_lambda_6ef69c79_operator_call

// @f4 0x1409e2810  bscore/BSTOptional.h:106
namespace ns_ConditionalClearValue_BSTValueEventSource_ViewCasterUpdateEvent {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a ready flag at +0x40 under its spin lock at +0x48.
struct LockedReadyOwner_48_40 {
    char unk000[0x40];
    bool ready;  // 40
    char unk041[0x7];
    BSSpinLock lock;  // 48
};

void BSTValueEventSource_ViewCasterUpdateEvent_ClearValue(LockedReadyOwner_48_40* owner) throw();  // does the work

// src: reasoned name (one instance of a template). Unless checking is asked for and the ready flag (read under the
// lock) is clear, does the work and returns true; otherwise returns false.
bool ConditionalClearValue_BSTValueEventSource_ViewCasterUpdateEvent(LockedReadyOwner_48_40* arContainer, int32_t aeCondition)
{
    if (aeCondition) {
        bool ready;
        {
            BSAutoSpinLock locker(&arContainer->lock);
            ready = arContainer->ready;
        }
        if (!ready) {
            return false;
        }
    }
    BSTValueEventSource_ViewCasterUpdateEvent_ClearValue(arContainer);
    return true;
}
}   // namespace ns_ConditionalClearValue_BSTValueEventSource_ViewCasterUpdateEvent

// @f4 0x1409e2900  bscore/bstarrayalg.h:197
namespace ns_Find_BSTValueRequestEvent_ViewCasterUpdateEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_BSTValueRequestEvent_ViewCasterUpdateEvent_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue, uint32_t aiStartIndex)
{
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTValueRequestEvent_ViewCasterUpdateEvent_ArrayEqualFunctor

// @f4 0x1409e2950  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTValueRequestEvent_ViewCasterUpdateEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_BSTEventSink_BSTValueRequestEvent_ViewCasterUpdateEvent(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTValueRequestEvent_ViewCasterUpdateEvent

// @f4 0x1409e29a0  bscore/bstarrayalg.h:197
namespace ns_Find_ViewCasterUpdateEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_ViewCasterUpdateEvent_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue, uint32_t aiStartIndex)
{
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_ViewCasterUpdateEvent_ArrayEqualFunctor

// @f4 0x1409e29f0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_ViewCasterUpdateEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_BSTEventSink_ViewCasterUpdateEvent(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_ViewCasterUpdateEvent

// @f4 0x1409e2a40  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_ViewCasterUpdateEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_ViewCasterUpdateEvent(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ViewCasterUpdateEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ViewCasterUpdateEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_BSTValueRequestEvent_ViewCasterUpdateEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ViewCasterUpdateEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ViewCasterUpdateEvent = BSTGlobalEvent_EventSource_ctor_ViewCasterUpdateEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ViewCasterUpdateEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_ViewCasterUpdateEvent

// @f4 0x1409e2a70  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_ViewCasterUpdateEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ViewCasterUpdateEvent_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ViewCasterUpdateEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_EventSource_ViewCasterUpdateEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_BSTGlobalEvent_ViewCasterUpdateEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_ViewCasterUpdateEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ViewCasterUpdateEvent = BSTGlobalEvent_EventSource_ViewCasterUpdateEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ViewCasterUpdateEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_ViewCasterUpdateEvent

// @f4 0x1409e2aa0  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_ViewCasterUpdateEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_ViewCasterUpdateEvent(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ViewCasterUpdateEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ViewCasterUpdateEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_ViewCasterUpdateEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ViewCasterUpdateEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ViewCasterUpdateEvent = BSTGlobalEvent_EventSource_ctor_ViewCasterUpdateEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ViewCasterUpdateEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_ViewCasterUpdateEvent

// @f4 0x1409e2ad0  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_ViewCasterUpdateEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ViewCasterUpdateEvent_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ViewCasterUpdateEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_EventSource_ViewCasterUpdateEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_EventSource_ViewCasterUpdateEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_ViewCasterUpdateEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ViewCasterUpdateEvent = BSTGlobalEvent_EventSource_ViewCasterUpdateEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ViewCasterUpdateEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_ViewCasterUpdateEvent

// @f4 0x1409e2b00  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTValueRequestEvent_ViewCasterUpdateEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_BSTValueRequestEvent_ViewCasterUpdateEvent_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTValueRequestEvent_ViewCasterUpdateEvent_ArrayEqualFunctor

// @f4 0x1409e2b60  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_ViewCasterUpdateEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_BSTEventSink_BSTValueRequestEvent_ViewCasterUpdateEvent(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_ViewCasterUpdateEvent

// @f4 0x1409e2bc0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_ViewCasterUpdateEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_ViewCasterUpdateEvent_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_ViewCasterUpdateEvent_ArrayEqualFunctor

// @f4 0x1409e2c20  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_ViewCasterUpdateEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_BSTEventSink_ViewCasterUpdateEvent(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_ViewCasterUpdateEvent

// @f4 0x1409e2c80  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_ViewCasterUpdateEvent {
// BSTGlobalEvent_Notify_ViewCasterUpdateEvent: lazy singleton accessor; stand-ins bind data by DAT_ symbols (L1/L10).
extern "C" void* BSTSingletonSDMBase_pinstanceS_EventSource_ViewCasterUpdateEvent;
extern "C" char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ViewCasterUpdateEvent;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern "C" void* BSTGlobalEvent_EventSource_ViewCasterUpdateEvent_ctor(void*, void*);
extern "C" void BSTEventSource_ViewCasterUpdateEvent_Notify(void*, void*);

void BSTGlobalEvent_Notify_ViewCasterUpdateEvent(void* arEvent) {
    void* p = BSTSingletonSDMBase_pinstanceS_EventSource_ViewCasterUpdateEvent;
    if (!p) {
        p = BSTGlobalEvent_EventSource_ViewCasterUpdateEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ViewCasterUpdateEvent, (char*)BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_ViewCasterUpdateEvent = p;
    }
    BSTEventSource_ViewCasterUpdateEvent_Notify((char*)p + 0x10, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_ViewCasterUpdateEvent

// @f4 0x1409e2cd0  bscore/BSTGlobalEvent.h:58
// BSTGlobalEvent_RegisterSink_BSTValueRequestEvent_ViewCasterUpdateEvent: lazy singleton accessor; stand-ins bind data by DAT_ symbols (L1/L10).
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ViewCasterUpdateEvent;
extern "C" char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ViewCasterUpdateEvent;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern "C" void* BSTGlobalEvent_EventSource_ctor_ViewCasterUpdateEvent(void*, void*);
extern "C" void BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_RegisterSink(void*, void*);

void BSTGlobalEvent_RegisterSink_BSTValueRequestEvent_ViewCasterUpdateEvent(void* self) {
    void* p = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ViewCasterUpdateEvent;
    if (!p) {
        p = BSTGlobalEvent_EventSource_ctor_ViewCasterUpdateEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ViewCasterUpdateEvent, (char*)BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ViewCasterUpdateEvent = p;
    }
    BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_RegisterSink((char*)p + 0x10, self);
}

// @f4 0x1409e2d40  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:426
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_ViewCaster {
struct hkVector4
{
    __m128 m_quad;
};

struct hkTransformf
{
    hkVector4 m_rotation;
    hkVector4 m_rotation_m_col1;
    hkVector4 m_rotation_m_col2;
    hkVector4 m_translation;
};

extern const hkVector4 g_vectorfConstants_34_m128_f32_0;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = g_vectorfConstants_34_m128_f32_0.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

void hknpClosestPointFuncs_compoundVsShape_ViewCaster(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData* queryFilterData, void* targetShape, hkTransformf* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped_ViewCaster(CollisionDetector* queryContext, const CollisionQuery* query, void* queryShapeInfo, void* targetShape,
                   const QueryFilterData* targetShapeFilterData, void* targetShapeInfo, const hkTransformf* queryToTarget,
                   bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    hkTransformf targetToQuery;
    __m128 c0 = queryToTarget->m_rotation.m_quad;
    __m128 c1 = queryToTarget->m_rotation_m_col1.m_quad;
    __m128 c2 = queryToTarget->m_rotation_m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_rotation.m_quad = c0;
    targetToQuery.m_rotation_m_col1.m_quad = c1;
    targetToQuery.m_rotation_m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShape;
    flippedQuery.filterData.materialId = targetShapeFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetShapeFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetShapeFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(queryContext->shapeA, queryContext->shapeB);

    hknpClosestPointFuncs_compoundVsShape_ViewCaster(queryContext, &flippedQuery, targetShapeInfo, query->shapeInfo, &query->filterData,
                  queryShapeInfo, &targetToQuery, !queryAndTargetSwapped, &flippedCollector);

    std::swap(queryContext->shapeA, queryContext->shapeB);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_ViewCaster

// @f4 0x1409e2ed0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_ViewCasterUpdateEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_ViewCasterUpdateEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_ViewCasterUpdateEvent

// @f4 0x1409e2ef0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_ViewCasterUpdateEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_ViewCasterUpdateEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_ViewCasterUpdateEvent_BSTArrayHeapAllocator_ctor

// @f4 0x1409e2f40  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_ctor {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class LocalBSTEventSource {
public:
    LocalBSTEventSource();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
LocalBSTEventSource::LocalBSTEventSource() : notifying(false)
{
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_ctor

// @f4 0x1409e2fb0  bscore/bstevent.h:126
namespace ns_BSTEventSource_ViewCasterUpdateEvent_ctor {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class LocalBSTEventSource {
public:
    LocalBSTEventSource();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
LocalBSTEventSource::LocalBSTEventSource() : notifying(false)
{
}
}   // namespace ns_BSTEventSource_ViewCasterUpdateEvent_ctor

// @f4 0x1409e32a0  bscore/BSTValueEvent.h:323
namespace ns_BSTValueEventSource_ViewCasterUpdateEvent_ctor {
extern "C" void* BSTValueEventSource_ViewCasterUpdateEvent_vftable[];
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ViewCasterUpdateEvent;
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern "C" uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ViewCasterUpdateEvent[];
extern "C" uint8_t* BSTGlobalEvent_EventSource_ctor_ViewCasterUpdateEvent(void* guard, uint8_t* arg);
extern "C" void BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_RegisterSink(void* mgrPlus10, void* self);
extern "C" void BSTValueEventSource_ViewCasterUpdateEvent_BroadcastEvent(void* self);

struct PadBase {
    uint8_t pad00[0x38];
    uint8_t flag;
    PadBase() { flag = 0; }
};

struct EventSink {
    void* vtbl;
    EventSink() { vtbl = BSTValueEventSource_ViewCasterUpdateEvent_vftable; }
};

struct EventSource : EventSink, PadBase {
    uint8_t pad_mid[0x7];
    LockFields lock;
    EventSource();
};

// Constructs the 7_BSTValueEventSource_VViewCasterUpdateEvent_6B value event source and registers it with its manager.
// src: reasoned name
EventSource::EventSource()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ViewCasterUpdateEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ViewCasterUpdateEvent = BSTGlobalEvent_EventSource_ctor_ViewCasterUpdateEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ViewCasterUpdateEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
    }
    BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_RegisterSink(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ViewCasterUpdateEvent + 0x10, this);
    BSTValueEventSource_ViewCasterUpdateEvent_BroadcastEvent(this);
}
}   // namespace ns_BSTValueEventSource_ViewCasterUpdateEvent_ctor

// @f4 0x1409e3580  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_ViewCasterUpdateEvent {
struct BSTEventSinkBSTValueRequestEventViewCasterUpdateEvent;  // BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventViewCasterUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_ViewCasterUpdateEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventViewCasterUpdateEventPtrArray::BSTArray_dtor_ViewCasterUpdateEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_ViewCasterUpdateEvent

// @f4 0x1409e35c0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_ViewCasterUpdateEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkViewCasterUpdateEvent;  // BSTEventSink<ViewCasterUpdateEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ViewCasterUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkViewCasterUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_ViewCasterUpdateEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkViewCasterUpdateEventPtrArray::BSTArray_BSTEventSink_ViewCasterUpdateEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_ViewCasterUpdateEvent_BSTArrayHeapAllocator_dtor

// @f4 0x1409e3630
namespace ns_BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_dtor {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_dtor

// @f4 0x1409e36d0
namespace ns_BSTEventSource_ViewCasterUpdateEvent_dtor {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_ViewCasterUpdateEvent_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_ViewCasterUpdateEvent_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_ViewCasterUpdateEvent_dtor

// @f4 0x1409e3860  bscore/BSTValueEvent.h:343
namespace ns_BSTValueEventSource_ViewCasterUpdateEvent_dtor {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x30];
	unsigned char u38;
	char pad39[0x7];
	unsigned char u40;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ViewCasterUpdateEvent;
extern void* BSTValueEventSource_ViewCasterUpdateEvent_vftable[];
extern void* BSTEventSink_BSTValueRequestEvent_ViewCasterUpdateEvent_vftable[];
void BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_UnregisterSink(unsigned __int64, Object*);
void BSTValueEventSource_ViewCasterUpdateEvent_ClearValue(Object*);

void BSTValueEventSource_ViewCasterUpdateEvent_dtor(Object* apThis)
{
	apThis->pVtable = BSTValueEventSource_ViewCasterUpdateEvent_vftable;
	unsigned __int64 v0 = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ViewCasterUpdateEvent;
	if (v0)
	{
	BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_UnregisterSink(v0 + 0x10, apThis);
	}
	BSTValueEventSource_ViewCasterUpdateEvent_ClearValue(apThis);
	if (apThis->u40)
	{
	if (apThis->u38)
	{
	apThis->u38 = 0;
	}
	apThis->u40 = 0;
	}
	apThis->pVtable = BSTEventSink_BSTValueRequestEvent_ViewCasterUpdateEvent_vftable;
}
}   // namespace ns_BSTValueEventSource_ViewCasterUpdateEvent_dtor

// @f4 0x1409e38c0
namespace ns_BSTGlobalEvent_EventSource_dtor_ViewCasterUpdateEvent {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ViewCasterUpdateEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor_ViewCasterUpdateEvent();
};
// BSTEventSource destructor.
void BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void LocalEventSource::BSTGlobalEvent_EventSource_dtor_ViewCasterUpdateEvent()
{
    BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ViewCasterUpdateEvent = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_dtor_ViewCasterUpdateEvent

// @f4 0x1409e38f0
namespace ns_BSTGlobalEvent_EventSource_ViewCasterUpdateEvent_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_ViewCasterUpdateEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_ViewCasterUpdateEvent_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_ViewCasterUpdateEvent_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void LocalEventSource::BSTGlobalEvent_EventSource_ViewCasterUpdateEvent_dtor()
{
    BSTEventSource_ViewCasterUpdateEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_ViewCasterUpdateEvent = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ViewCasterUpdateEvent_dtor

// @f4 0x1409e3980  Havok/common/base/types/hkrefptr.inl:109
void hkRefPtr_hknpSphereShape_operator_assign(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}

// @f4 0x1409e3a40
namespace ns_ViewCasterUpdateData_operator_assign {
template <class T>
struct Optional
{
    T value;
    bool engaged;

    void Reset()
    {
        if (engaged)
            engaged = false;
    }

    Optional& operator=(const Optional& other)
    {
        if (&other != this)
        {
            if (other.engaged)
            {
                if (engaged)
                {
                    value = other.value;
                }
                else
                {
                    value = other.value;
                    engaged = true;
                }
            }
            else
            {
                Reset();
            }
        }
        return *this;
    }
};

struct SnapshotData
{
    float unk00;
    float unk04;
    float unk08;
    float unk0C;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
    uint8_t unk28;
    Optional<uint32_t> unk2C;

    SnapshotData& ViewCasterUpdateData_operator_assign(const SnapshotData& other);
};

SnapshotData& SnapshotData::ViewCasterUpdateData_operator_assign(const SnapshotData& other)
{
    unk00 = other.unk00;
    unk04 = other.unk04;
    unk08 = other.unk08;
    unk0C = other.unk0C;
    unk10 = other.unk10;
    unk18 = other.unk18;
    unk20 = other.unk20;
    unk28 = other.unk28;
    unk2C = other.unk2C;
    return *this;
}
}   // namespace ns_ViewCasterUpdateData_operator_assign

// @f4 0x1409e3ab0  bscore/BSTArray.inl:1595
class NiObject {
public:
    bool BSTArrayConstIterator_BSTEventSink_ViewCasterUpdateEvent_operator_ne(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTArrayConstIterator_BSTEventSink_ViewCasterUpdateEvent_operator_ne(const NiObject* other)
{
    return vtable != other->vtable;
}

// @f4 0x1409e3ac0  bscore/BSTArray.inl:471
namespace ns_BSTArray_operator_index_BSTValueRequestEvent {
// BSTArray_operator_index_BSTValueRequestEvent: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object {
    uint64_t* data;  // 00

    uint64_t* BSTArray_operator_index_BSTValueRequestEvent(uint32_t a_index);
};

uint64_t* Object::BSTArray_operator_index_BSTValueRequestEvent(uint32_t aiIndex)
{
    return &data[aiIndex];
}
}   // namespace ns_BSTArray_operator_index_BSTValueRequestEvent

// @f4 0x1409e3ad0  bscore/BSTArray.inl:471
namespace ns_BSTArray_operator_index_BSTEventSink_ViewCasterUpdateEvent {
// BSTArray_operator_index_BSTEventSink_ViewCasterUpdateEvent: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object {
    uint64_t* data;  // 00

    uint64_t* BSTArray_operator_index_BSTEventSink_ViewCasterUpdateEvent(uint32_t a_index);
};

uint64_t* Object::BSTArray_operator_index_BSTEventSink_ViewCasterUpdateEvent(uint32_t aiIndex)
{
    return &data[aiIndex];
}
}   // namespace ns_BSTArray_operator_index_BSTEventSink_ViewCasterUpdateEvent

// @f4 0x1409e3ae0  bscore/BSTArray.inl:1707
// src: reasoned name. An object with a void* field at +0x0.
struct FieldHolder_ptr_0 {
    void* field;  // 0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* BSTArrayIterator_BSTEventSink_ViewCasterUpdateEvent_operator_mul(const FieldHolder_ptr_0* holder)
{
    return holder->field;
}

// @f4 0x1409e3af0  bscore/BSTArray.inl:1729
namespace ns_BSTArrayIterator_BSTEventSink_ViewCasterUpdateEvent_operator_inc {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayIterator_BSTEventSink_ViewCasterUpdateEvent_operator_inc(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace ns_BSTArrayIterator_BSTEventSink_ViewCasterUpdateEvent_operator_inc

// @f4 0x1409e3b00  bscore/bstarrayalg.h:184
bool ArrayEqualFunctor_operator_call_BSTValueRequestEvent(void* apThis, void** appLeft, void** appRight)
{
	return *appLeft == *appRight;
}

// @f4 0x1409e3b10  bscore/bstarrayalg.h:184
bool ArrayEqualFunctor_operator_call_BSTEventSink_ViewCasterUpdateEvent(void* apThis, void** appLeft, void** appRight)
{
	return *appLeft == *appRight;
}

// @f4 0x1409e3b20
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTEventSink_BSTValueRequestEvent_ViewCasterUpdateEvent_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTEventSink_scalar_deleting_dtor_ViewCasterUpdateEvent(void** self, uint32_t flags) {
    *self = BSTEventSink_BSTValueRequestEvent_ViewCasterUpdateEvent_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x1409e3b70
namespace ns_BSTValueEventSource_ViewCasterUpdateEvent_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

class ViewCasterUpdateEvent;

struct EventSourceOwner
{
    uint8_t unk00[0x10];
    uint64_t sinkList;
};
extern EventSourceOwner* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ViewCasterUpdateEvent;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* object, bool aligned);
void BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_UnregisterSink(void* sinkList, void* sink) throw();


template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual void ProcessEvent(const T& event) = 0;
};

template <class T>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T> >
{
public:
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    bool hasPending;
    uint8_t unk39[7];
    bool hasValue;

    virtual ~BSTValueEventSource();
    virtual void ProcessEvent(const BSTValueRequestEvent<T>& event) {}
};

void BSTValueEventSource_ViewCasterUpdateEvent_ClearValue(void* source) throw();

template <class T>
BSTValueEventSource<T>::~BSTValueEventSource()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ViewCasterUpdateEvent)
    {
        BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_UnregisterSink(&BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ViewCasterUpdateEvent->sinkList, this);
    }
    BSTValueEventSource_ViewCasterUpdateEvent_ClearValue(this);
    if (hasValue)
    {
        if (hasPending)
        {
            hasPending = false;
        }
        hasValue = false;
    }
}

BSTValueEventSource<ViewCasterUpdateEvent>* BSTValueEventSource_ViewCasterUpdateEvent_scalar_deleting_dtor(BSTValueEventSource<ViewCasterUpdateEvent>* source, unsigned int flags)
{
    source->BSTValueEventSource<ViewCasterUpdateEvent>::~BSTValueEventSource();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, source, false);
    }
    return source;
}
}   // namespace ns_BSTValueEventSource_ViewCasterUpdateEvent_scalar_deleting_dtor

// @f4 0x1409e3c10
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_ViewCasterUpdateEvent {
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ViewCasterUpdateEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventViewCasterUpdateEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventViewCasterUpdateEvent(void* object, uint32_t flags) {
    BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ViewCasterUpdateEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_ViewCasterUpdateEvent

// @f4 0x1409e3c80
namespace ns_BSTGlobalEvent_EventSource_ViewCasterUpdateEvent_scalar_deleting_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_ViewCasterUpdateEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_ViewCasterUpdateEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfViewCasterUpdateEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfViewCasterUpdateEvent(void* object, uint32_t flags) {
    BSTEventSource_ViewCasterUpdateEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_ViewCasterUpdateEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ViewCasterUpdateEvent_scalar_deleting_dtor

// @f4 0x1409e3cf0
namespace ns_ViewCasterUpdateData_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned name. A heap object whose only non-trivial member is an optional value with its flag at +0x30.
struct ViewCasterUpdateData {
    char unk00[0x30];
    bool eActorLifeState_hasValue;  // 30
};

// src: reasoned name (the scalar deleting destructor of such an object, written out). Clears the optional's flag
// and returns the memory to the engine heap when bit 0 of flags is set.
ViewCasterUpdateData* ViewCasterUpdateData_scalar_deleting_dtor(ViewCasterUpdateData* holder, uint32_t flags)
{
    if (holder->eActorLifeState_hasValue) {
        holder->eActorLifeState_hasValue = false;
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace ns_ViewCasterUpdateData_scalar_deleting_dtor

// @f4 0x1409e3d40  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_ViewCasterUpdateEvent {
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a copy of the pointer at item to the end of the array and returns its index, or 0xFFFFFFFF when it could not grow.
uint32_t BSTArray_Add_ViewCasterUpdateEvent(PointerArray* array, void* const* aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_ViewCasterUpdateEvent

// @f4 0x1409e3da0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_ViewCasterUpdateEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_ViewCasterUpdateEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_ViewCasterUpdateEvent_BSTArrayHeapAllocator_Add

// @f4 0x1409e3e00  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_ViewCasterUpdateEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_BSTValueRequestEvent_ViewCasterUpdateEvent(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_ViewCasterUpdateEvent

// @f4 0x1409e3e40  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSink_ViewCasterUpdateEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_BSTEventSink_ViewCasterUpdateEvent(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_ViewCasterUpdateEvent

// @f4 0x1409e3fc0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_ViewCasterUpdateEvent {
struct BSTEventSinkBSTValueRequestEventViewCasterUpdateEvent;  // BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventViewCasterUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventViewCasterUpdateEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_ViewCasterUpdateEvent

// @f4 0x1409e3ff0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_ViewCasterUpdateEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkViewCasterUpdateEvent;  // BSTEventSink<ViewCasterUpdateEvent>

// BSTArray<BSTEventSink<ViewCasterUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkViewCasterUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkViewCasterUpdateEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_ViewCasterUpdateEvent_BSTArrayHeapAllocator_Clear

// @f4 0x1409e4060  bscore/BSTValueEvent.h:392
namespace ns_BSTValueEventSource_ViewCasterUpdateEvent_ClearValue {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t flags);
void BSTValueEventSource_ViewCasterUpdateEvent_BroadcastEvent(void* object);

struct StateHolder {
    uint8_t unk000[0x38];
    uint8_t innerFlag;
    uint8_t unk039[0x07];
    uint8_t outerFlag;
    uint8_t unk041[0x07];
    BSSpinLock lock;
};

void BSTValueEventSource_ViewCasterUpdateEvent_ClearValue(StateHolder* holder)
{
    BSSpinLock* lock = &holder->lock;
    BSSpinLock_Lock(lock, 0);

    if (holder->outerFlag != 0)
    {
        if (holder->innerFlag != 0)
            holder->innerFlag = 0;
        holder->outerFlag = 0;
    }

    BSTValueEventSource_ViewCasterUpdateEvent_BroadcastEvent(holder);

    if (lock != 0)
    {
        uint32_t current = lock->lockCount;
        uint32_t remaining = current - 1;
        if (remaining == 0)
        {
            lock->owningThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, remaining, current);
        }
        else
        {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}
}   // namespace ns_BSTValueEventSource_ViewCasterUpdateEvent_ClearValue

// @f4 0x1409e4260  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_ViewCasterUpdateEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventViewCasterUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventViewCasterUpdateEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventViewCasterUpdateEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ViewCasterUpdateEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventViewCasterUpdateEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventViewCasterUpdateEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ViewCasterUpdateEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ViewCasterUpdateEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventViewCasterUpdateEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ViewCasterUpdateEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_ViewCasterUpdateEvent

// @f4 0x1409e4290  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_ViewCasterUpdateEvent {
// BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceViewCasterUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceViewCasterUpdateEvent();
};

extern BSTGlobalEvent_EventSourceViewCasterUpdateEvent* BSTSingletonSDMBase_pinstanceS_EventSource_ViewCasterUpdateEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceViewCasterUpdateEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceViewCasterUpdateEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ViewCasterUpdateEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ViewCasterUpdateEvent->~BSTGlobalEvent_EventSourceViewCasterUpdateEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_ViewCasterUpdateEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_ViewCasterUpdateEvent

// @f4 0x1409e42c0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_ViewCasterUpdateEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventViewCasterUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventViewCasterUpdateEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventViewCasterUpdateEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ViewCasterUpdateEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventViewCasterUpdateEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventViewCasterUpdateEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ViewCasterUpdateEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ViewCasterUpdateEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventViewCasterUpdateEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ViewCasterUpdateEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_ViewCasterUpdateEvent

// @f4 0x1409e42f0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_ViewCasterUpdateEvent {
// BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceViewCasterUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceViewCasterUpdateEvent();
};

extern BSTGlobalEvent_EventSourceViewCasterUpdateEvent* BSTSingletonSDMBase_pinstanceS_EventSource_ViewCasterUpdateEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>>>>
struct BSTGlobalEvent_EventSourceViewCasterUpdateEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceViewCasterUpdateEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ViewCasterUpdateEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ViewCasterUpdateEvent->~BSTGlobalEvent_EventSourceViewCasterUpdateEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_ViewCasterUpdateEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_ViewCasterUpdateEvent

// @f4 0x1409e4320  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_ViewCasterUpdateEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems_BSTValueRequestEvent_ViewCasterUpdateEvent(PointerArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(void*));
}
}   // namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_ViewCasterUpdateEvent

// @f4 0x1409e4350  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTEventSink_ViewCasterUpdateEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems_BSTEventSink_ViewCasterUpdateEvent(PointerArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(void*));
}
}   // namespace ns_BSTArray_MoveItems_BSTEventSink_ViewCasterUpdateEvent

// @f4 0x1409e4380  bscore/bstevent.h:207
namespace ns_BSTEventSource_ViewCasterUpdateEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_ViewCasterUpdateEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_ViewCasterUpdateEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_ViewCasterUpdateEvent_Notify

// @f4 0x1409e46e0  bscore/BSTValueEvent.h:437
namespace ns_BSTValueEventSource_ViewCasterUpdateEvent_ProcessEvent {
struct SpinLock
{
    long owner;
    volatile long count;
};

void BSSpinLock_Lock(SpinLock* lock, uint32_t spinLimit);

struct ScopedLock
{
    SpinLock* lock;

    void Enter(SpinLock* source)
    {
        lock = source;
        BSSpinLock_Lock(lock, 0);
    }

    void Leave()
    {
        if (lock)
        {
            const long previous = lock->count;
            const long remaining = previous - 1;
            if (!remaining)
            {
                lock->owner = remaining;
                _mm_mfence();
                _InterlockedCompareExchange(&lock->count, remaining, previous);
            }
            else
            {
                _InterlockedDecrement(&lock->count);
            }
        }
    }
};

struct StoredRequest
{
    uint32_t sourceId;
    uint32_t targetId;
    uint32_t type;
    uint32_t flags;
    const void* source;
    const void* target;
    uint32_t priority;
    __declspec(align(8)) bool queued;
    uint32_t overridePriority;
    bool hasOverride;

    StoredRequest() {}

    explicit StoredRequest(const StoredRequest& request)
        : sourceId(request.sourceId), targetId(request.targetId),
          type(request.type), flags(request.flags), source(request.source),
          target(request.target), priority(request.priority), queued(request.queued),
          hasOverride(false)
    {
        if (request.hasOverride)
        {
            overridePriority = request.overridePriority;
            hasOverride = true;
        }
    }
};

struct RequestSnapshot
{
    StoredRequest request;
    bool active;

    RequestSnapshot() : active(false) {}

    explicit RequestSnapshot(const StoredRequest& source)
        : request(source), active(true) {}
};
struct RequestSink;
struct SinkDispatch
{
    void (*destroy)(RequestSink*);
    void (*receive)(RequestSink*, const RequestSnapshot*, uint32_t);
};
struct RequestSink
{
    const SinkDispatch* dispatch;
};

struct RequestState
{
    void* dispatch;
    StoredRequest request;
    bool active;
    __declspec(align(8)) SpinLock lock;

    uint32_t BSTValueEventSource_ViewCasterUpdateEvent_ProcessEvent(RequestSink* const& output);
};

uint32_t RequestState::BSTValueEventSource_ViewCasterUpdateEvent_ProcessEvent(RequestSink* const& arEvent)
{
    ScopedLock guard;
    guard.Enter(&lock);
    RequestSink* sink = arEvent;
    if (active)
    {
        RequestSnapshot snapshot(request);
        sink->dispatch->receive(sink, &snapshot, 0);
    }
    else
    {
        RequestSnapshot snapshot;
        sink->dispatch->receive(sink, &snapshot, 0);
    }
    guard.Leave();
    return Continue;
}
}   // namespace ns_BSTValueEventSource_ViewCasterUpdateEvent_ProcessEvent

// @f4 0x1409e47c0  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_ViewCasterUpdateEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
struct BSTValueRequestEvent;
struct ViewCasterUpdateEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ViewCasterUpdateEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent> >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ViewCasterUpdateEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ViewCasterUpdateEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ViewCasterUpdateEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_ViewCasterUpdateEvent

// @f4 0x1409e4800  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ViewCasterUpdateEvent_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

struct ViewCasterUpdateEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<ViewCasterUpdateEvent >* BSTSingletonSDMBase_pinstanceS_EventSource_ViewCasterUpdateEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<ViewCasterUpdateEvent >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ViewCasterUpdateEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ViewCasterUpdateEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_EventSource_ViewCasterUpdateEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ViewCasterUpdateEvent_ProcessEvent

// @f4 0x1409e4930  bscore/BSTValueEvent.h:385
namespace ns_BSTValueEventSource_ViewCasterUpdateEvent_QHasValue {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a flag at +0x40 guarded by the lock at +0x48.
struct LockedFlagF40L48 {
    char unk00[0x40];
    bool flag;            // 40
    char pad[0x7];
    BSSpinLock lock;      // 48
};

// src: reasoned name (one instance of a template). Reads the flag under the lock.
bool BSTValueEventSource_ViewCasterUpdateEvent_QHasValue(LockedFlagF40L48* object)
{
    BSAutoSpinLock locker(&object->lock);
    return object->flag;
}
}   // namespace ns_BSTValueEventSource_ViewCasterUpdateEvent_QHasValue

// @f4 0x1409e4ab0  bscore/bstevent.h:131
namespace ns_BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_RegisterSink(RegistrationLists* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(pSink);
	else
		lists->inactive.AddUnique(pSink);
	uint32_t index = lists->pending.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	uint32_t count = lists->lock.lockCount;
	if (count - 1 == 0)
	{
		lists->lock.owningThread = 0;
		_mm_mfence();
		_InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, count);
	}
	else
	{
		_InterlockedDecrement((long*)&lists->lock.lockCount);
	}
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_RegisterSink

// @f4 0x1409e4c60  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTValueRequestEvent_ViewCasterUpdateEvent {
void BSTArray_RemoveFast_BSTValueRequestEvent_ViewCasterUpdateEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSTValueRequestEvent_ViewCasterUpdateEvent

// @f4 0x1409e4cc0  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BSTEventSink_ViewCasterUpdateEvent(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}

// @f4 0x1409e4d20  bscore/BSTOptional.h:242
namespace ns_BSTOptional_ViewCasterUpdateData_SetValue {
struct OptInt {
    int32_t value;   // 00
    bool engaged;    // 04
    OptInt(const OptInt& o) : engaged(false)
    {
        if (o.engaged) {
            new (&value) int32_t(o.value);
            engaged = true;
        }
    }
};

struct ViewCasterUpdateData {
    uint32_t a, b, c, d;  // 00
    uint64_t e;           // 10
    uint64_t f;           // 18
    uint32_t g;           // 20
    uint32_t pad24;
    uint8_t h;            // 28
    OptInt opt;  // 2c
    ViewCasterUpdateData(const ViewCasterUpdateData& o) : a(o.a), b(o.b), c(o.c), d(o.d), e(o.e), f(o.f), g(o.g), h(o.h), opt(o.opt) {}
};

struct Optional {
    ViewCasterUpdateData data;   // 00
    bool engaged;         // 38
    void BSTOptional_ViewCasterUpdateData_SetValue(const ViewCasterUpdateData& value);
};

void ViewCasterUpdateData_operator_assign(Optional* self, const ViewCasterUpdateData& value);

void Optional::BSTOptional_ViewCasterUpdateData_SetValue(const ViewCasterUpdateData& arValue)
{
    if (engaged) {
        ViewCasterUpdateData_operator_assign(this, arValue);
        return;
    }
    new (&data) ViewCasterUpdateData(arValue);
    engaged = true;
}
}   // namespace ns_BSTOptional_ViewCasterUpdateData_SetValue

// @f4 0x1409e4d80  bscore/BSTOptional.h:242
void BSTOptional_NiPoint3_SetValue(char* self, const float* val) {
    float* dst = (float*)self;
    if (self[0xC]) {
        dst[0] = val[0];
        dst[1] = val[1];
        dst[2] = val[2];
    } else {
        dst[0] = val[0];
        dst[1] = val[1];
        dst[2] = val[2];
        self[0xC] = 1;
    }
}

// @f4 0x1409e4da0  bscore/BSTOptional.h:258
uint32_t BSTOptional_ACTOR_LIFE_STATE_SetValue_ViewCaster(uint64_t self, uint64_t arValue)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(self + 0x4);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arValue);
    *reinterpret_cast<uint32_t*>(self) = value2;
    if (value1 != 0) {
        return value2;
    }
    *reinterpret_cast<uint8_t*>(self + 0x4) = 1;
    return value2;
}

// @f4 0x1409e4db0  bscore/BSTOptional.h:242
struct TargetStruct
{
    uint32_t unk00;
    uint8_t unk04;
};

extern "C" void BSTOptional_ACTOR_LIFE_STATE_SetValue_ViewCaster_2(TargetStruct* self, uint32_t* src)
{
    uint32_t val = *src;
    self->unk00 = val;
    if (self->unk04 == 0)
    {
        self->unk04 = 1;
    }
}

// @f4 0x1409e4dc0  bscore/BSTOptional.h:275
namespace ns_BSTOptional_ViewCasterUpdateData_SetValueIfDifferent {
enum ACTOR_LIFE_STATE
{
	ACTOR_LIFE_STATE_ALIVE = 0
};

template <class T>
class BSTOptional
{
public:
	T& Value() { return *reinterpret_cast<T*>(&AlignedBuffer); }
	const T& Value() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }

	int HasEqualValue(const T& arValue) const
	{
		if (!hasValue)
			return 0;
		return Value().IsEqual(arValue);
	}

	void CopyFrom(const BSTOptional& arOther)
	{
		hasValue = false;
		if (arOther.hasValue)
		{
			T* pValue = &Value();
			*pValue = arOther.Value();
			hasValue = true;
		}
	}

	bool SetValueIfDifferent(const T& arValue);

	typename std::aligned_storage<sizeof(T), std::alignment_of<T>::value>::type AlignedBuffer;
	bool hasValue;
};

struct ViewCasterData
{
	uint32_t hActivatePickRef_iBits;
	uint32_t hMagnetismRef_iBits;
	uint32_t hTelekinesisPickRef_iBits;
	uint32_t hDialoguePickRef_iBits;
	uint64_t pAVObject;
	uint64_t pShapeCastAVObject;
	uint32_t uiCollisionGroup;
};

struct ViewCasterUpdateData
{
	ViewCasterUpdateData& operator=(const ViewCasterUpdateData& arOther);

	int IsEqual(const ViewCasterUpdateData& arOther) const
	{
		if (PlayerShouldActivate != arOther.PlayerShouldActivate)
			return 0;
		if (eActorLifeState.hasValue != arOther.eActorLifeState.hasValue)
			return 0;
		if (eActorLifeState.hasValue && eActorLifeState.Value() != arOther.eActorLifeState.Value())
			return 0;
		if (CurrentVCData.hActivatePickRef_iBits != arOther.CurrentVCData.hActivatePickRef_iBits || CurrentVCData.hMagnetismRef_iBits != arOther.CurrentVCData.hMagnetismRef_iBits ||
			CurrentVCData.hTelekinesisPickRef_iBits != arOther.CurrentVCData.hTelekinesisPickRef_iBits || CurrentVCData.hDialoguePickRef_iBits != arOther.CurrentVCData.hDialoguePickRef_iBits ||
			CurrentVCData.pAVObject != arOther.CurrentVCData.pAVObject || CurrentVCData.pShapeCastAVObject != arOther.CurrentVCData.pShapeCastAVObject ||
			CurrentVCData.uiCollisionGroup != arOther.CurrentVCData.uiCollisionGroup)
			return 0;
		return 1;
	}

	void CopyFrom(const ViewCasterUpdateData& arOther)
	{
		CurrentVCData.hActivatePickRef_iBits = arOther.CurrentVCData.hActivatePickRef_iBits;
		CurrentVCData.hMagnetismRef_iBits = arOther.CurrentVCData.hMagnetismRef_iBits;
		CurrentVCData.hTelekinesisPickRef_iBits = arOther.CurrentVCData.hTelekinesisPickRef_iBits;
		CurrentVCData.hDialoguePickRef_iBits = arOther.CurrentVCData.hDialoguePickRef_iBits;
		CurrentVCData.pAVObject = arOther.CurrentVCData.pAVObject;
		CurrentVCData.pShapeCastAVObject = arOther.CurrentVCData.pShapeCastAVObject;
		CurrentVCData.uiCollisionGroup = arOther.CurrentVCData.uiCollisionGroup;
		PlayerShouldActivate = arOther.PlayerShouldActivate;
		eActorLifeState.CopyFrom(arOther.eActorLifeState);
	}

	ViewCasterData CurrentVCData;
	bool PlayerShouldActivate;
	BSTOptional<ACTOR_LIFE_STATE> eActorLifeState;
};

// src: PC_PDB_2019 0x1409e4dc0
template <>
bool BSTOptional<ViewCasterUpdateData>::SetValueIfDifferent(const ViewCasterUpdateData& arValue)
{
	uint8_t bSame = HasEqualValue(arValue);
	bool bDifferent = bSame == 0;
	if (bDifferent)
	{
		if (hasValue)
		{
			Value() = arValue;
		}
		else
		{
			Value().CopyFrom(arValue);
			hasValue = true;
		}
	}
	return bDifferent;
}
}   // namespace ns_BSTOptional_ViewCasterUpdateData_SetValueIfDifferent

// @f4 0x1409e4eb0  bscore/BSTValueEvent.h:353
namespace ns_BSTValueEventSource_ViewCasterUpdateEvent_SetValueIfDifferent {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object whose value at +8 is guarded by the lock at +0x48.
struct LockedValueOwner48 {
    void* vtable;          // 00
    char value[0x40];      // 08
    BSSpinLock lock;       // 48
};

bool BSTOptional_ViewCasterUpdateData_SetValueIfDifferent(void* value, const void* newValue) throw();  // stores the value; whether it changed
void BSTValueEventSource_ViewCasterUpdateEvent_BroadcastEvent(LockedValueOwner48* owner) throw();          // tells the owner's listeners

// src: reasoned name (one instance of a template). Under the lock, stores the value and, when it changed, tells
// the listeners; returns whether it changed.
bool BSTValueEventSource_ViewCasterUpdateEvent_SetValueIfDifferent(LockedValueOwner48* owner, const void* arValue)
{
    BSAutoSpinLock locker(&owner->lock);
    bool changed = BSTOptional_ViewCasterUpdateData_SetValueIfDifferent(owner->value, arValue);
    if (changed) {
        BSTValueEventSource_ViewCasterUpdateEvent_BroadcastEvent(owner);
    }
    return changed;
}
}   // namespace ns_BSTValueEventSource_ViewCasterUpdateEvent_SetValueIfDifferent

// @f4 0x1409e4f40  bscore/bstevent.h:166
namespace ns_BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_UnregisterSink {
extern "C" {
// src: reasoned
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
// src: reasoned
void BSTArray_RemoveFast_BSTValueRequestEvent_ViewCasterUpdateEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

// src: modding community
template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

// src: modding community
struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink; exact owner unverified  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_BSTValueRequestEvent_ViewCasterUpdateEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_UnregisterSink

// @f4 0x142a74ae0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ViewCaster {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ViewCaster();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ViewCaster() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ViewCaster);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ViewCaster

// @f4 0x142a74b10  bsmain/bspointerhandlemanager.h:614
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ViewCaster {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ViewCaster()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ViewCaster

// @f4 0x142a74b20  bscore/bstsingleton.h:138
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x142a74b70  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ViewCaster {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ViewCaster;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ViewCaster()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ViewCaster);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ViewCaster

// @f4 0x142a74b80  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ViewCaster {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ViewCaster;

void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ViewCaster()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ViewCaster);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ViewCaster

// @f4 0x142a74b90  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ViewCaster {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ViewCaster;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ViewCaster()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ViewCaster);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ViewCaster

// @f4 0x142a74ba0  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ViewCaster;

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ViewCaster()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ViewCaster);
}

// @f4 0x142a74bb0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ViewCaster {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ViewCaster;

void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ViewCaster()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ViewCaster);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ViewCaster

// @f4 0x142a74bc0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ViewCaster {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ViewCaster;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ViewCaster()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ViewCaster);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ViewCaster

// @f4 0x142a74bd0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_ViewCaster {
extern float DEG_1_ViewCaster;
extern float real_41700000;
extern float DEG_15_ViewCaster;

void init_DEG_15_ViewCaster()
{
	DEG_15_ViewCaster = real_41700000 * DEG_1_ViewCaster;
}
}   // namespace ns_init_DEG_15_ViewCaster

// @f4 0x142a74bf0  bscore/bscoremath.h:56
namespace ns_init_DEG_180_ViewCaster {
extern float DEG_1_ViewCaster;
extern float real_43340000;
extern float DEG_180_ViewCaster;

void init_DEG_180_ViewCaster()
{
	DEG_180_ViewCaster = real_43340000 * DEG_1_ViewCaster;
}
}   // namespace ns_init_DEG_180_ViewCaster

// @f4 0x142a74c10  bscore/bscoremath.h:44
namespace ns_init_DEG_1_ViewCaster {
extern float DEG_TO_RAD_ViewCaster;
extern float DEG_1_ViewCaster;

void init_DEG_1_ViewCaster()
{
    DEG_1_ViewCaster = DEG_TO_RAD_ViewCaster;
}
}   // namespace ns_init_DEG_1_ViewCaster

// @f4 0x142a74c30  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_ViewCaster[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ViewCaster()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_ViewCaster, 0);
}

// @f4 0x142a74e60  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_ViewCaster {
extern float fHk2BSScaleSC_ViewCaster;
extern float fBS2HkScaleSC_ViewCaster;

float init_bhkConvert_fBS2HkScaleSC_ViewCaster()
{
    fBS2HkScaleSC_ViewCaster = 1.0f / fHk2BSScaleSC_ViewCaster;
    return 1.0f / fHk2BSScaleSC_ViewCaster;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_ViewCaster

// @f4 0x142a74f60  game/ai/ViewCaster.cpp:74
namespace ns_init_fMaxActivateHeadingDiff_G {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1(void*);
};

extern Object* SettingT_INISettingCollection_pCollection;
extern __declspec(thread) int etMemContextS;
extern float fMaxActivateHeadingDiff_G_uValue_str;
extern float DEG_180_ViewCaster;
extern unsigned char fMaxActivateHeadingDiff_G[];
void SettingT_INISettingCollection_InitCollection(float);
void atexit_atonexit(void (*)());
void atexit_fMaxActivateHeadingDiff_G();

void init_fMaxActivateHeadingDiff_G()
{
    fMaxActivateHeadingDiff_G_uValue_str = DEG_180_ViewCaster;
    int value = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection(DEG_180_ViewCaster);
    SettingT_INISettingCollection_pCollection->vf1(fMaxActivateHeadingDiff_G);
    etMemContextS = value;
    atexit_atonexit(atexit_fMaxActivateHeadingDiff_G);
}
}   // namespace ns_init_fMaxActivateHeadingDiff_G

// @f4 0x142a74fe0  bspathfinding/MovementDefines.h:247
extern float DEG_15_ViewCaster;
extern float fMaxAngleToConsiderForwardC_ViewCaster;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_ViewCaster()
{
    fMaxAngleToConsiderForwardC_ViewCaster = DEG_15_ViewCaster;
}

// @f4 0x142a75000  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ViewCaster {
extern float DEG_15_ViewCaster;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_ViewCaster;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ViewCaster()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_ViewCaster = DEG_15_ViewCaster;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ViewCaster

// @f4 0x142a75020  game/ai/ViewCaster.cpp:77
namespace ns_init_fMinTerminalActivateDotProduct {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1(void*);
};

extern Object* SettingT_INISettingCollection_pCollection;
extern __declspec(thread) int etMemContextS;
extern float DEG_TO_RAD_ViewCaster;
extern float fMinTerminalActivateDotProduct_uValue_str;
extern unsigned char fMinTerminalActivateDotProduct[];
void SettingT_INISettingCollection_InitCollection();
void atexit_atonexit(void (*)());
float sinf_2(float);
void atexit_fMinTerminalActivateDotProduct();

void init_fMinTerminalActivateDotProduct()
{
    fMinTerminalActivateDotProduct_uValue_str = sinf_2(DEG_TO_RAD_ViewCaster * 3e+01f);
    int value = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->vf1(fMinTerminalActivateDotProduct);
    etMemContextS = value;
    atexit_atonexit(atexit_fMinTerminalActivateDotProduct);
}
}   // namespace ns_init_fMinTerminalActivateDotProduct

// @f4 0x142a750b0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_ViewCaster {
extern float DEG_1_ViewCaster;
extern float fSmallAngleS_ViewCaster;

void init_Movement_Constants_fSmallAngleS_ViewCaster()
{
    fSmallAngleS_ViewCaster = DEG_1_ViewCaster;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_ViewCaster

// @f4 0x142a750d0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ViewCaster {
extern float DEG_1_ViewCaster;
extern float fSmallAngleSpeedS_ViewCaster;

void init_Movement_Constants_fSmallAngleSpeedS_ViewCaster()
{
    fSmallAngleSpeedS_ViewCaster = DEG_1_ViewCaster;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ViewCaster

// @f4 0x142a75280  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_ViewCaster {
extern float fBS2HkScaleSC_ViewCaster;
extern float vBS2HkScaleSC_ViewCaster;
extern float vBS2HkScaleSC_m128_f32_1_ViewCaster;
extern float vBS2HkScaleSC_m128_f32_2_ViewCaster;

void init_bhkConvert_vBS2HkScaleSC_ViewCaster()
{
	vBS2HkScaleSC_ViewCaster = fBS2HkScaleSC_ViewCaster;
	vBS2HkScaleSC_m128_f32_1_ViewCaster = fBS2HkScaleSC_ViewCaster;
	vBS2HkScaleSC_m128_f32_2_ViewCaster = fBS2HkScaleSC_ViewCaster;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_ViewCaster

// @f4 0x142a752b0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_ViewCaster {
extern float fHk2BSScaleSC_ViewCaster;
extern float vHk2BSScaleSC_ViewCaster;
extern float vHk2BSScaleSC_m128_f32_1_ViewCaster;
extern float vHk2BSScaleSC_m128_f32_2_ViewCaster;

void init_bhkConvert_vHk2BSScaleSC_ViewCaster()
{
	vHk2BSScaleSC_ViewCaster = fHk2BSScaleSC_ViewCaster;
	vHk2BSScaleSC_m128_f32_1_ViewCaster = fHk2BSScaleSC_ViewCaster;
	vHk2BSScaleSC_m128_f32_2_ViewCaster = fHk2BSScaleSC_ViewCaster;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_ViewCaster

// @f4 0x142bc6830
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ViewCaster {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ViewCaster()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ViewCaster

// @f4 0x142bc6890
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ViewCaster {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ViewCaster()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ViewCaster

// @f4 0x142bc68a0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ViewCaster()
{
}

// @f4 0x142bc68b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ViewCaster {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ViewCaster()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ViewCaster

// @f4 0x142bc68c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ViewCaster {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ViewCaster()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ViewCaster

// @f4 0x142bc68d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ViewCaster {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ViewCaster()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ViewCaster

// @f4 0x142bc68e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ViewCaster {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ViewCaster()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ViewCaster

// @f4 0x142bc6ab0
namespace ns_atexit_fMaxActivateHeadingDiff_G {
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

// The INI setting "fMaxActivateHeadingDiff:Interface".
extern SettingT<INISettingCollection> fMaxActivateHeadingDiff_G;

// Exit-time destructor of the INI setting "fMaxActivateHeadingDiff:Interface".  src: STRING "fMaxActivateHeadingDiff:Interface" (the setting's key)
void DestroyINISetting_fMaxActivateHeadingDiff_Interface()
{
    fMaxActivateHeadingDiff_G.~SettingT();
}
}   // namespace ns_atexit_fMaxActivateHeadingDiff_G

// @f4 0x142bc6af0
namespace ns_atexit_fMinTerminalActivateDotProduct {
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

// The INI setting "fMinTerminalActivateDotProduct:Gameplay".
extern SettingT<INISettingCollection> fMinTerminalActivateDotProduct;

// Exit-time destructor of the INI setting "fMinTerminalActivateDotProduct:Gameplay".  src: STRING "fMinTerminalActivateDotProduct:Gameplay" (the setting's key)
void DestroyINISetting_fMinTerminalActivateDotProduct_Gameplay()
{
    fMinTerminalActivateDotProduct.~SettingT();
}
}   // namespace ns_atexit_fMinTerminalActivateDotProduct

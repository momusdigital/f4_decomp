// Functions of shared/misc/Workshop in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "BaseFormComponent.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <string.h>
#include "BSSimpleList.h"
#include "TESForm.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/DispatchField.h"
#include "shared/DispatchSource.h"
#include "shared/Point3.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "BSReadWriteLock.h"
#include "Actor.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "IAnimationGraphManagerHolder.h"
#include "ActorValueOwner.h"
#include "shared/ReferenceHandle.h"
#include "hkPlanarPrelude.h"
#include "shared/hknpQueryFilterData.h"
#include "shared/HandleManager.h"
#include "BSPointerHandle.h"
#include "shared/BSPointerHandleManagerInterface.h"
#include "BSTArray_inst.h"
#include "shared/RefBase.h"
#include "shared/BSTArrayIterator.h"
#include "types/BGSKeyword.h"
#include "types/TBO_InstanceData.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/TESObjectCELL.h"
#include "types/TESConditionItem.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/BGSPickupPutdownSounds.h"
#include "types/TESDescription.h"
#include "NiPoint3A.h"
#include "OBJ_REFR.h"
#include "types/LOADED_REF_DATA.h"
#include "types/ExtraDataList.h"
#include "TESObjectREFR.h"
#include "enums/BSContainer.h"
#include "enums/BSVisit.h"

// @f4 0x1401edcb0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:1831
namespace ns_hkMath_quadAsin_Workshop {
extern __m128 hkMath_hkSse_signMask;
extern __m128 hkMath_hkSse_floatOne;
extern __m128 hkMath_hkSse_floatHalf;
extern __m128 hkMath_hkSse_piOver2;
extern __m128 linearLimit_Workshop;
extern __m128 coeff4_Workshop;
extern __m128 coeff3_Workshop;
extern __m128 coeff2_Workshop;
extern __m128 coeff1_Workshop;
extern __m128 coeff0_Workshop;

// Four-lane arcsine: polynomial on |x| <= 0.5, half-angle identity above it.
// src: Havok 2014.1.0 SDK (hkSseMathFuncs.inl, quadAsin)
__m128 hkMath_quadAsin_Workshop(const __m128* xx) {
    __m128 a = _mm_andnot_ps(hkMath_hkSse_signMask, *xx);
    a = _mm_min_ps(hkMath_hkSse_floatOne, a);
    __m128 sign = _mm_and_ps(hkMath_hkSse_signMask, *xx);

    __m128 lessLimit = _mm_cmplt_ps(a, linearLimit_Workshop);

    __m128 zGT = _mm_mul_ps(hkMath_hkSse_floatHalf, _mm_sub_ps(hkMath_hkSse_floatOne, a));
    __m128 xGT = _mm_sqrt_ps(zGT);

    __m128 xLE = a;
    __m128 zLE = _mm_mul_ps(xLE, xLE);

    __m128 rangeMask = _mm_cmpgt_ps(a, hkMath_hkSse_floatHalf);
    __m128 x = _mm_or_ps(_mm_andnot_ps(rangeMask, xLE), _mm_and_ps(rangeMask, xGT));
    __m128 z = _mm_or_ps(_mm_andnot_ps(rangeMask, zLE), _mm_and_ps(rangeMask, zGT));

    __m128 zz = _mm_mul_ps(coeff4_Workshop, z);
    zz = _mm_add_ps(coeff3_Workshop, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(coeff2_Workshop, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(coeff1_Workshop, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(coeff0_Workshop, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_mul_ps(zz, x);
    zz = _mm_add_ps(zz, x);

    __m128 zzGT = _mm_add_ps(zz, zz);
    zzGT = _mm_sub_ps(hkMath_hkSse_piOver2, zzGT);
    zz = _mm_or_ps(_mm_andnot_ps(rangeMask, zz), _mm_and_ps(rangeMask, zzGT));

    zz = _mm_or_ps(_mm_andnot_ps(lessLimit, zz), _mm_and_ps(lessLimit, a));

    return _mm_xor_ps(zz, sign);
}
}   // namespace ns_hkMath_quadAsin_Workshop

// @f4 0x1401eddb0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:2043
extern const __m128 hkMath_hkSse_floatOne;
extern const __m128 hkMath_hkSse_signMask;
extern const __m128 coeff4_Workshop;
extern const __m128 hkMath_hkSse_floatHalf;
extern const __m128 linearLimit_Workshop;
extern const __m128 hkMath_hkSse_piOver2;
extern const __m128 coeff3_Workshop;
extern const __m128 coeff2_Workshop;
extern const __m128 coeff1_Workshop;
extern const __m128 coeff0_Workshop;

// Four-wide polynomial approximation with a half-angle reduction above one half.
__m128 hkMath_quadAcos_Workshop(__m128 value)
{
    __m128 magnitude = _mm_min_ps(hkMath_hkSse_floatOne, _mm_andnot_ps(hkMath_hkSse_signMask, value));
    __m128 sign = _mm_and_ps(value, hkMath_hkSse_signMask);
    __m128 reduced = _mm_mul_ps(_mm_sub_ps(hkMath_hkSse_floatOne, magnitude), hkMath_hkSse_floatHalf);
    __m128 isSmall = _mm_cmplt_ps(magnitude, linearLimit_Workshop);
    __m128 isLarge = _mm_cmplt_ps(hkMath_hkSse_floatHalf, magnitude);
    __m128 root = _mm_sqrt_ps(reduced);
    __m128 x = _mm_or_ps(_mm_and_ps(root, isLarge), _mm_andnot_ps(isLarge, magnitude));
    __m128 y = _mm_or_ps(_mm_andnot_ps(isLarge, _mm_mul_ps(magnitude, magnitude)), _mm_and_ps(isLarge, reduced));
    __m128 poly = _mm_mul_ps(coeff4_Workshop, y);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff3_Workshop), y);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff2_Workshop), y);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff1_Workshop), y);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff0_Workshop), y);
    __m128 result = _mm_add_ps(_mm_mul_ps(poly, x), x);
    __m128 folded = _mm_or_ps(_mm_and_ps(_mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(result, result)), isLarge), _mm_andnot_ps(isLarge, result));
    __m128 selected = _mm_or_ps(_mm_andnot_ps(isSmall, folded), _mm_and_ps(isSmall, magnitude));
    return _mm_sub_ps(hkMath_hkSse_piOver2, _mm_xor_ps(selected, sign));
}

// @f4 0x1401eded0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:2156
namespace ns_hkMath_acos_Workshop {
extern __m128 hkMath_hkSse_signMask;
extern __m128 hkMath_hkSse_floatOne;
extern __m128 hkMath_hkSse_floatHalf;
extern __m128 hkMath_hkSse_piOver2;
extern __m128 linearLimit_Workshop;
extern __m128 coeff4_Workshop;
extern __m128 coeff3_Workshop;
extern __m128 coeff2_Workshop;
extern __m128 coeff1_Workshop;
extern __m128 coeff0_Workshop;

// Scalar inverse-trigonometric approximation computed in vector registers.
float hkMath_acos_Workshop(float r)
{
    __m128 input = _mm_load_ss(&r);
    __m128 sign = _mm_and_ps(hkMath_hkSse_signMask, input);
    __m128 magnitude = _mm_andnot_ps(hkMath_hkSse_signMask, input);
    __m128 clamped = _mm_min_ps(hkMath_hkSse_floatOne, magnitude);
    __m128 remainder = _mm_sub_ps(hkMath_hkSse_floatOne, clamped);
    __m128 small = _mm_cmplt_ps(clamped, linearLimit_Workshop);
    __m128 halved = _mm_mul_ps(remainder, hkMath_hkSse_floatHalf);
    __m128 large = _mm_cmplt_ps(hkMath_hkSse_floatHalf, clamped);
    __m128 root = _mm_sqrt_ps(halved);
    __m128 maskedRoot = _mm_and_ps(root, large);
    __m128 maskedClamped = _mm_andnot_ps(large, clamped);
    __m128 base = _mm_or_ps(maskedRoot, maskedClamped);
    __m128 square = _mm_mul_ps(clamped, clamped);
    __m128 maskedSquare = _mm_andnot_ps(large, square);
    __m128 maskedHalved = _mm_and_ps(large, halved);
    __m128 arg = _mm_or_ps(maskedSquare, maskedHalved);
    __m128 poly = _mm_mul_ps(arg, coeff4_Workshop);
    poly = _mm_add_ps(poly, coeff3_Workshop);
    poly = _mm_mul_ps(poly, arg);
    poly = _mm_add_ps(poly, coeff2_Workshop);
    poly = _mm_mul_ps(poly, arg);
    poly = _mm_add_ps(poly, coeff1_Workshop);
    poly = _mm_mul_ps(poly, arg);
    poly = _mm_add_ps(poly, coeff0_Workshop);
    poly = _mm_mul_ps(poly, arg);
    __m128 scaled = _mm_mul_ps(poly, base);
    __m128 biased = _mm_add_ps(scaled, base);
    __m128 doubled = _mm_add_ps(biased, biased);
    __m128 reflected = _mm_sub_ps(hkMath_hkSse_piOver2, doubled);
    __m128 maskedReflected = _mm_and_ps(reflected, large);
    __m128 maskedBiased = _mm_andnot_ps(large, biased);
    __m128 result = _mm_or_ps(maskedReflected, maskedBiased);
    __m128 maskedResult = _mm_andnot_ps(small, result);
    __m128 maskedClampedSmall = _mm_and_ps(small, clamped);
    result = _mm_or_ps(maskedResult, maskedClampedSmall);
    result = _mm_xor_ps(result, sign);
    result = _mm_sub_ps(hkMath_hkSse_piOver2, result);
    return _mm_cvtss_f32(result);
}
}   // namespace ns_hkMath_acos_Workshop

// @f4 0x1401f4010  shared/misc/Workshop.cpp:16766
struct Object;
struct Owner;
Owner* Workshop_QSource_Workshop_PowerOffEvent(Object* object);
void BSTEventSource_Workshop_PowerOffEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_RegisterForPowerOff(Object* object)
{
    BSTEventSource_Workshop_PowerOffEvent_RegisterSink(Workshop_QSource_Workshop_PowerOffEvent(object), object);
}

// @f4 0x1401f4040  shared/misc/Workshop.cpp:16773
namespace ns_Workshop_UnregisterForPowerOff {
struct Object;
struct Owner;
Owner* Workshop_QSource_Workshop_PowerOffEvent(Object* object);
void BSTEventSource_Workshop_PowerOffEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_UnregisterForPowerOff(Object* apSink)
{
    BSTEventSource_Workshop_PowerOffEvent_UnregisterSink(Workshop_QSource_Workshop_PowerOffEvent(apSink), apSink);
}
}   // namespace ns_Workshop_UnregisterForPowerOff

// @f4 0x1401f4070  shared/misc/Workshop.cpp:16780
struct Object;
struct Owner;
Owner* Workshop_QSource_Workshop_BuildableAreaEvent(Object* object);
void BSTEventSource_Workshop_BuildableAreaEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_RegisterForBuildableAreaEvent(Object* object)
{
    BSTEventSource_Workshop_BuildableAreaEvent_RegisterSink(Workshop_QSource_Workshop_BuildableAreaEvent(object), object);
}

// @f4 0x1401f40a0  shared/misc/Workshop.cpp:16787
namespace ns_Workshop_UnregisterForBuildableAreaEvent {
struct Object;
struct Owner;
Owner* Workshop_QSource_Workshop_BuildableAreaEvent(Object* object);
void BSTEventSource_Workshop_BuildableAreaEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_UnregisterForBuildableAreaEvent(Object* apSink)
{
    BSTEventSource_Workshop_BuildableAreaEvent_UnregisterSink(Workshop_QSource_Workshop_BuildableAreaEvent(apSink), apSink);
}
}   // namespace ns_Workshop_UnregisterForBuildableAreaEvent

// @f4 0x1401f40d0  shared/misc/Workshop.cpp:16794
struct Object;
struct Owner;
Owner* Workshop_QSource_PickRefUpdateEvent(Object* object);
void BSTEventSource_PickRefUpdateEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_RegisterForPickRefChangeEvent(Object* object)
{
    BSTEventSource_PickRefUpdateEvent_RegisterSink(Workshop_QSource_PickRefUpdateEvent(object), object);
}

// @f4 0x1401f4100  shared/misc/Workshop.cpp:16801
namespace ns_Workshop_UnregisterForPickRefChangeEvent {
struct Object;
struct Owner;
Owner* Workshop_QSource_PickRefUpdateEvent(Object* object);
void BSTEventSource_PickRefUpdateEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_UnregisterForPickRefChangeEvent(Object* apSink)
{
    BSTEventSource_PickRefUpdateEvent_UnregisterSink(Workshop_QSource_PickRefUpdateEvent(apSink), apSink);
}
}   // namespace ns_Workshop_UnregisterForPickRefChangeEvent

// @f4 0x1401f4130  shared/misc/Workshop.cpp:16808
struct Object;
struct Owner;
Owner* Workshop_QSource_Workshop_ItemScrappedEvent(Object* object);
void BSTEventSource_Workshop_ItemScrappedEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_RegisterForItemScrappedEvent(Object* object)
{
    BSTEventSource_Workshop_ItemScrappedEvent_RegisterSink(Workshop_QSource_Workshop_ItemScrappedEvent(object), object);
}

// @f4 0x1401f4160  shared/misc/Workshop.cpp:16815
namespace ns_Workshop_UnregisterForItemScrappedEvent {
struct Object;
struct Owner;
Owner* Workshop_QSource_Workshop_ItemScrappedEvent(Object* object);
void BSTEventSource_Workshop_ItemScrappedEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_UnregisterForItemScrappedEvent(Object* apSink)
{
    BSTEventSource_Workshop_ItemScrappedEvent_UnregisterSink(Workshop_QSource_Workshop_ItemScrappedEvent(apSink), apSink);
}
}   // namespace ns_Workshop_UnregisterForItemScrappedEvent

// @f4 0x1401f4190  shared/misc/Workshop.cpp:16824
struct Object;
struct Owner;
Owner* Workshop_QSource_Workshop_WorkshopModeEvent(Object* object);
void BSTEventSource_Workshop_WorkshopModeEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_RegisterForWorkshopModeEvent(Object* object)
{
    BSTEventSource_Workshop_WorkshopModeEvent_RegisterSink(Workshop_QSource_Workshop_WorkshopModeEvent(object), object);
}

// @f4 0x1401f41c0  shared/misc/Workshop.cpp:16833
namespace ns_Workshop_UnregisterForWorkshopModeEvent {
struct Object;
struct Owner;
Owner* Workshop_QSource_Workshop_WorkshopModeEvent(Object* object);
void BSTEventSource_Workshop_WorkshopModeEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_UnregisterForWorkshopModeEvent(Object* apSink)
{
    BSTEventSource_Workshop_WorkshopModeEvent_UnregisterSink(Workshop_QSource_Workshop_WorkshopModeEvent(apSink), apSink);
}
}   // namespace ns_Workshop_UnregisterForWorkshopModeEvent

// @f4 0x1401f41f0  shared/misc/Workshop.cpp:16843
struct Object;
struct Owner;
Owner* Workshop_QSource_Workshop_PlacementStatusEvent(Object* object);
void BSTEventSource_Workshop_PlacementStatusEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_RegisterForPlacementStatusEvent(Object* object)
{
    BSTEventSource_Workshop_PlacementStatusEvent_RegisterSink(Workshop_QSource_Workshop_PlacementStatusEvent(object), object);
}

// @f4 0x1401f4220  shared/misc/Workshop.cpp:16852
namespace ns_Workshop_UnregisterForPlacementStatusEvent {
struct Object;
struct Owner;
Owner* Workshop_QSource_Workshop_PlacementStatusEvent(Object* object);
void BSTEventSource_Workshop_PlacementStatusEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_UnregisterForPlacementStatusEvent(Object* apSink)
{
    BSTEventSource_Workshop_PlacementStatusEvent_UnregisterSink(Workshop_QSource_Workshop_PlacementStatusEvent(apSink), apSink);
}
}   // namespace ns_Workshop_UnregisterForPlacementStatusEvent

// @f4 0x1401f44d0  shared/misc/Workshop.cpp:6388
#pragma push_macro("LocalBSExtraData")
#pragma push_macro("LocalBSPointerHandle")
#pragma push_macro("LocalBSReadWriteLock")
#pragma push_macro("LocalBSTArray")
#pragma push_macro("LocalBSUntypedPointerHandle")
#pragma push_macro("LocalBaseExtraList")
#pragma push_macro("LocalExtraDataList")
#pragma push_macro("LocalGridIter")
#pragma push_macro("LocalPowerGrid")
#pragma push_macro("LocalReadGuard")
#pragma push_macro("LocalReferenceHandle")
#pragma push_macro("LocalTESObjectREFR")
#pragma push_macro("LocalWorkshopState")
namespace ns_Workshop_HandleReferenceEvent {
// addr: 0x1401f44d0
// src: public symbol, PC_PDB_2019 0x1401f44d0

#define LocalBSReadWriteLock BSReadWriteLock
#define LocalBaseExtraList BaseExtraList
#define LocalBSExtraData BSExtraData
#define LocalPowerGrid PowerGrid
#define LocalGridIter GridIter
#define LocalExtraDataList ExtraDataList
#define LocalWorkshopState WorkshopState
#define LocalBSUntypedPointerHandle BSUntypedPointerHandle
#define LocalBSPointerHandle BSPointerHandle
#define LocalReferenceHandle ReferenceHandle
#define LocalBSTArray BSTArray
#define LocalTESObjectREFR TESObjectREFR
#define LocalReadGuard ReadGuard

class LocalPowerGrid;

class LocalBSReadWriteLock {
public:
    void LockForRead();
    void LockForWrite();
    void UnlockRead();
    void UnlockWrite();
    uint32_t value;
};

class LocalBSExtraData;

class LocalBaseExtraList {
public:
    // src: PC_PDB_2019 0x140080680
    LocalBSExtraData* GetExtraData(unsigned char aType) const;
    char storage[0x18];
};

// A pointer-like cursor over the power-grid list held by the extra data.
class LocalGridIter {
public:
    LocalPowerGrid** p;
    LocalGridIter(LocalPowerGrid** ap) : p(ap) {}
    LocalPowerGrid* operator*() const { return *p; }
    LocalGridIter& operator++() { ++p; return *this; }
    bool operator!=(const LocalGridIter& o) const { return p != o.p; }
};

// src: PC_PDB_2019 0x140080680
class LocalBSExtraData {
public:
    char pad0[0x20];
    LocalPowerGrid** items;
    char pad1[8];
    uint32_t count;
    LocalGridIter begin() const { LocalPowerGrid** r = 0; if (count) r = items; return LocalGridIter(r); }
    LocalGridIter end() const { LocalPowerGrid** r = 0; if (count) r = items + count; return LocalGridIter(r); }
};

class ExtraDataList {
public:
    char pad0[8];
    LocalBaseExtraList ExtraData;
    LocalBSReadWriteLock ExtraRWLock;
};

class LocalWorkshopState {
public:
    char pad0[0x360];
    uint32_t flags;
};

template <int A, int B>
class LocalBSUntypedPointerHandle {
public:
    uint32_t bits;
};

class TESObjectREFR;

template <class T, class U>
class LocalBSPointerHandle {
public:
    LocalBSPointerHandle() {}
    LocalBSPointerHandle(const LocalBSPointerHandle&) {}
    uint32_t raw;
    uint32_t salt;
};

typedef LocalBSPointerHandle<TESObjectREFR, LocalBSUntypedPointerHandle<21, 5> > LocalReferenceHandle;

template <class T, class U>
class LocalBSTArray {
public:
    char storage[32];
};

template <class T, class U>
unsigned int AddUnique(LocalBSTArray<T, U>& aArray, const T& aValue);

class TESObjectREFR {
public:
    virtual void vf0() = 0;
    virtual void GetFormComponentType() = 0;
    virtual void InitializeDataComponent() = 0;
    virtual void ClearDataComponent() = 0;
    virtual void InitComponent() = 0;
    virtual void vf5() = 0;
    virtual void vf6() = 0;
    virtual void InitializeData() = 0;
    virtual void ClearData() = 0;
    virtual void Load() = 0;
    virtual void LoadPartial() = 0;
    virtual void LoadEdit() = 0;
    virtual void CreateDuplicateForm() = 0;
    virtual void updateRefs(unsigned int) = 0;

    char pad0[0x100 - 8];
    ExtraDataList* spExtraList;

    // src: PC_PDB_2019 0x140411410
    LocalReferenceHandle GetHandle();
};

extern LocalWorkshopState* pSaveLoadGame;
extern LocalBSReadWriteLock Workshop_RecalculateResourcesALock;
extern LocalBSTArray<LocalReferenceHandle, BSTArrayHeapAllocator> Workshop_RecalculateResourcesA;
extern int Workshop_RecalculateResourcesA_iSize;
extern float Workshop_RecalculateResourcesTimer;

// src: PC_PDB_2019 0x140210480
extern "C" int Workshop_lambda_9dd53f43_operator_call(TESObjectREFR** aRef, LocalPowerGrid* aGrid);

namespace TerminalUtils {
// src: PC_PDB_2019 0x140204610
void EstablishTerminalLinks(TESObjectREFR& aRef);
}

namespace Workshop {

// Holds the read lock while the extra data is consulted.
class LocalReadGuard {
public:
    LocalBSReadWriteLock* pLock;
};

// src: public symbol, PC_PDB_2019 0x1401f44d0
void Workshop_HandleReferenceEvent(TESObjectREFR& arWorkshop, TESObjectREFR& arReference, bool aDeactivated);

}

// src: public symbol, PC_PDB_2019 0x1401f44d0
void Workshop::Workshop_HandleReferenceEvent(TESObjectREFR& arWorkshop, TESObjectREFR& arReference, bool aDeactivated)
{
    ExtraDataList* extras = arWorkshop.spExtraList;
    LocalReadGuard guard = { &extras->ExtraRWLock };
    guard.pLock->LockForRead();
    LocalBSExtraData* extra = extras->ExtraData.GetExtraData(0xBF);
    if (guard.pLock)
        guard.pLock->UnlockRead();

    if (extra && !((static_cast<unsigned char>(pSaveLoadGame->flags >> 1)) & 1)) {
        TESObjectREFR* ref = &arReference;
        LocalGridIter it = extra->begin();
        LocalGridIter end = extra->end();
        for (; it != end; ++it) {
            if (!Workshop_lambda_9dd53f43_operator_call(&ref, *it))
                break;
        }
    }

    arWorkshop.updateRefs(0x200);

    Workshop_RecalculateResourcesALock.LockForWrite();
    if (Workshop_RecalculateResourcesA_iSize == 0)
        Workshop_RecalculateResourcesTimer = 0.5f;
    AddUnique(Workshop_RecalculateResourcesA, arWorkshop.GetHandle());
    Workshop_RecalculateResourcesALock.UnlockWrite();

    TerminalUtils::EstablishTerminalLinks(arWorkshop);
}
}   // namespace ns_Workshop_HandleReferenceEvent
#pragma pop_macro("LocalBSExtraData")
#pragma pop_macro("LocalBSPointerHandle")
#pragma pop_macro("LocalBSReadWriteLock")
#pragma pop_macro("LocalBSTArray")
#pragma pop_macro("LocalBSUntypedPointerHandle")
#pragma pop_macro("LocalBaseExtraList")
#pragma pop_macro("LocalExtraDataList")
#pragma pop_macro("LocalGridIter")
#pragma pop_macro("LocalPowerGrid")
#pragma pop_macro("LocalReadGuard")
#pragma pop_macro("LocalReferenceHandle")
#pragma pop_macro("LocalTESObjectREFR")
#pragma pop_macro("LocalWorkshopState")

// @f4 0x1401f45f0  shared/misc/Workshop.cpp:6433
namespace ns_Workshop_HandleReferenceDestructionEvent {
struct ActorValueInfo;

struct ActorValue
{
    uint8_t pad00[0x340];
    ActorValueInfo* powerGenerated; // +0x340
    ActorValueInfo* powerRequired;  // +0x348
};

struct ActorValueOwner
{
    virtual ~ActorValueOwner();
    virtual void GetActorValue();
    virtual void GetPermanentActorValue();
    virtual float GetValue(const ActorValueInfo* apValue) const; // +0x18
};

struct ObjectRefHandle
{
    uint32_t handle;
    ObjectRefHandle() : handle(0) {}
    ObjectRefHandle(const ObjectRefHandle& arOther) : handle(arOther.handle) {}
};

struct TESObjectREFR
{
    uint8_t pad00[0x58];
    ActorValueOwner avOwner; // +0x58

    float GetActorValue(const ActorValueInfo* apValue) const
    {
        return avOwner.GetValue(apValue);
    }

    ObjectRefHandle GetHandle(); // GetHandle
};

struct ScriptEventItem
{
    uint8_t pad00[0x16c];
    uint32_t flags; // +0x16c
    uint32_t state; // +0x170

    bool IsFlag1() const
    {
        return (static_cast<uint8_t>(flags >> 1) & 1) != 0;
    }
};

template <class T>
struct HeapAllocator
{
    T* data;
    uint32_t capacity;
};

template <class T>
struct SimpleArray
{
    HeapAllocator<T> allocator;
    uint32_t size;

    T* begin()
    {
        T* p = 0;
        if (size)
            p = allocator.data;
        return p;
    }

    T* end()
    {
        T* p = 0;
        if (size)
            p = allocator.data + size;
        return p;
    }
};

struct DestructionFunctor
{
    TESObjectREFR& reference;
    bool& destroyed;
    bool& repaired;

    DestructionFunctor(TESObjectREFR& arRef, bool& abDestroyed, bool& abRepaired)
        : reference(arRef), destroyed(abDestroyed), repaired(abRepaired)
    {
    }

    int32_t Workshop_lambda_73807de3_operator_call(ScriptEventItem* apItem) const;
};

struct DataHandler
{
    uint8_t pad00[0x998];
    SimpleArray<ScriptEventItem*> items; // +0x998, size at +0x9a8

    template <class F>
    void ForEachItem(const F& func)
    {
        for (ScriptEventItem* item : items)
        {
            if (item && item->state == 9 && !item->IsFlag1())
            {
                if (func.Workshop_lambda_73807de3_operator_call(item) == 0)
                    break;
            }
        }
    }
};


extern DataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern BSReadWriteLock Workshop_RecalculateResourcesALock;
extern SimpleArray<ObjectRefHandle> Workshop_RecalculateResourcesA;
extern float Workshop_RecalculateResourcesTimer;
extern float Workshop_fRecalculateResourcesMaxTime_uValue_str;

extern void Workshop_HandleReferenceEvent(TESObjectREFR& arWorkshop, TESObjectREFR& arReference, bool abDestroyed);
extern ActorValue& BSTSingletonImplicit_ActorValue_QInstance();
extern void Workshop_CalculatePowerRating(const TESObjectREFR& arWorkshop);
extern uint32_t AddUnique_BSPointerHandle_TESObjectREFR(SimpleArray<ObjectRefHandle>& arArray, const ObjectRefHandle& arHandle);

namespace Workshop
{
// src: PC_PDB_2019 0x1401f45f0
void HandleReferenceDestructionEvent(TESObjectREFR& arWorkshop, TESObjectREFR& arReference, bool aDestroyed, bool aRepaired)
{
    DataHandler* dh = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
    dh->ForEachItem(DestructionFunctor(arReference, aDestroyed, aRepaired));

    Workshop_HandleReferenceEvent(arWorkshop, arReference, aDestroyed);

    if (arReference.GetActorValue(BSTSingletonImplicit_ActorValue_QInstance().powerGenerated) > 0.0f ||
        arReference.GetActorValue(BSTSingletonImplicit_ActorValue_QInstance().powerRequired) > 0.0f)
    {
        Workshop_CalculatePowerRating(arWorkshop);
        Workshop_RecalculateResourcesALock.LockForWrite();
        if (Workshop_RecalculateResourcesA.size == 0)
        {
            Workshop_RecalculateResourcesTimer = Workshop_fRecalculateResourcesMaxTime_uValue_str;
        }
        AddUnique_BSPointerHandle_TESObjectREFR(Workshop_RecalculateResourcesA, arWorkshop.GetHandle());
        Workshop_RecalculateResourcesALock.UnlockWrite();
    }
}
} // namespace Workshop
}   // namespace ns_Workshop_HandleReferenceDestructionEvent

// @f4 0x1401f4750  shared/misc/Workshop.cpp:7562
void Workshop_InitItemRecipeMaps(void* apThis);

void* Workshop_AutoItemRecipeMaps_ctor(void* apThis)
{
	Workshop_InitItemRecipeMaps(apThis);
	return apThis;
}

// @f4 0x1401f4780  shared/misc/Workshop.cpp:7928
namespace ns_Workshop_HasRecipe {
// Resolves the object for the given owner.  src: traced callee
extern "C" void* TESObjectREFR_GetOriginalObjectReference(void* self);

// The resolved object's flag byte.  src: reasoned name
struct TESBoundObject {
    uint8_t m_pad00[0x18];
    uint8_t m_ucFlags18;   // +0x18
};

// The owner object.  src: reasoned name
struct TESObjectREFR {
    uint8_t m_pad00[0x1a];
    uint8_t cFormType;   // +0x1a
    uint8_t m_pad1b[0xc5];
    TESBoundObject* data_pObjectReference;   // +0xe0
};

// Returns the low flag bit of the resolved object.  src: reasoned name
uint8_t Workshop_HasRecipe(TESObjectREFR* arRef)
{
    TESObjectREFR* pKind = (arRef->cFormType == 0x41) ? arRef : 0;
    TESBoundObject* pResolved = pKind ? (TESBoundObject*)TESObjectREFR_GetOriginalObjectReference(arRef) : arRef->data_pObjectReference;

    bool bInverse = !(bool)(pResolved->m_ucFlags18 & 1);
    return (uint8_t)!bInverse;
}
}   // namespace ns_Workshop_HasRecipe

// @f4 0x1401f4960  shared/misc/Workshop.cpp:11454
namespace ns_Workshop_IsReferenceWithinBuildableArea {
class TESWorldSpace;
class TESObjectCELL {
public:
    TESWorldSpace* GetWorldSpace() const {
        const uint16_t flags = *(reinterpret_cast<const char*>(this) + 0x40);
        return flags & 1 ? 0 : *reinterpret_cast<TESWorldSpace* const*>(reinterpret_cast<const char*>(this) + 0xc8);
    }
    bool InSameSpace(const TESObjectCELL* other) const {
        const TESWorldSpace* otherWorld = other ? other->GetWorldSpace() : 0;
        const TESWorldSpace* world = GetWorldSpace();
        bool sameSpace = false;
        if (world)
            sameSpace = world == otherWorld;
        else
            sameSpace = !otherWorld && this == other;
        return sameSpace;
    }
};
class TESObjectREFR {
public:
    const TESObjectCELL* ParentCell() const {
        return *reinterpret_cast<TESObjectCELL* const*>(reinterpret_cast<const char*>(this) + 0xb8);
    }
    const NiPoint3& Position() const {
        return *reinterpret_cast<const NiPoint3*>(reinterpret_cast<const char*>(this) + 0xd0);
    }
};
namespace Workshop {
    bool IsLocationWithinBuildableArea(const TESObjectREFR&, const NiPoint3&);

    // src: PC_PDB_2019 0x1401f4960
    bool IsReferenceWithinBuildableArea(const TESObjectREFR& arWorkshop, const TESObjectREFR& arRef)
    {
        const TESObjectCELL* cell = arRef.ParentCell();
        bool inArea = false;
        if (!cell || cell->InSameSpace(arWorkshop.ParentCell()))
            inArea = IsLocationWithinBuildableArea(arWorkshop, arRef.Position());
        return inArea;
    }
}
}   // namespace ns_Workshop_IsReferenceWithinBuildableArea

// @f4 0x1401f49d0  shared/misc/Workshop.cpp:7640
namespace ns_Workshop_WorkshopCanSelectRef {
// Base form fields used here.
class TESFileArray;
struct TESBoundObject
{
    void* vtable;
    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t formID;
};

struct TESObjectREFR
{
    void* vtable;
    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t formID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    uint8_t reserved1b[0xc5];
    TESBoundObject* data_pObjectReference;
};

// One slot of the form-ID set; an unused slot has no next pointer.
struct FormIDEntry
{
    uint32_t formID;
    FormIDEntry* next;
};

extern uint32_t Workshop_ScrappableItemsMap_uiSize;     // capacity of the excluded form-ID set
extern FormIDEntry* Workshop_ScrappableItemsMap_pTerminator; // end-of-chain sentinel of the set
extern FormIDEntry* Workshop_ScrappableItemsMap_pTable; // slots of the set

TESBoundObject* TESObjectREFR_GetOriginalObjectReference(TESObjectREFR* reference);
void BSCRC32_GenerateCRC_2(uint32_t* checksum, uint32_t key, uint32_t seed);

// Returns false when the reference's base form is in the excluded form-ID set.
bool Workshop_WorkshopCanSelectRef(TESObjectREFR* reference)
{
    TESObjectREFR* actor = reference->cFormType == 0x41 ? reference : 0;
    TESBoundObject* base;
    if (actor)
    {
        base = TESObjectREFR_GetOriginalObjectReference(reference);
    }
    else
    {
        base = reference->data_pObjectReference;
    }
    uint32_t formID = base->formID;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, formID, 0);
    if (Workshop_ScrappableItemsMap_pTable)
    {
        FormIDEntry* entry = &Workshop_ScrappableItemsMap_pTable[hash & (Workshop_ScrappableItemsMap_uiSize - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->formID == formID)
                {
                    return false;
                }
                entry = entry->next;
            } while (entry && entry != Workshop_ScrappableItemsMap_pTerminator);
        }
    }
    return true;
}
}   // namespace ns_Workshop_WorkshopCanSelectRef

// @f4 0x1401f4a60  shared/misc/Workshop.cpp:7808
namespace ns_Workshop_WorkshopCanScrapRef {
struct BGSKeyword;
struct TESBoundObject;
struct TESObjectREFR;

extern unsigned __int64 WorkshopNoScrapKeyword_DO_pForm;  // WorkshopNoScrapKeyword_DO.pForm  // src: PDB 1.10.155

extern "C"
{
    bool TESContainer_ContainerCanHoldForm(TESBoundObject* apForm);   // TESContainer::ContainerCanHoldForm  // src: PDB 1.10.155
    bool Workshop_HasRecipe(TESObjectREFR* arRef);     // Workshop::HasRecipe  // src: PDB 1.10.155
    void* ExtraDataList_GetExtraData(void* apExtraList, unsigned char aType);  // ExtraDataList::GetExtraData  // src: PDB 1.10.155
}

struct IKeywordFormBase  // src: PDB 1.10.155
{
    virtual void slot0();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, void* apArgument);  // src: PDB 1.10.155
};

struct REFRVtbl  // src: reasoned
{
    char pad0[0x5a8];
    TESBoundObject* (*IsProjectile)(TESObjectREFR* apSelf);  // src: PDB 1.10.155
};

struct TESBoundObject  // src: PDB 1.10.155
{
    char pad0[0x1a];
    unsigned char cFormType;  // src: PDB 1.10.155
    char pad1[0x158 - 0x1b];
    unsigned __int64 unk158;  // src: PDB 1.10.155
};

class ExtraDataList;
struct TESObjectREFR  // src: PDB 1.10.155
{
    REFRVtbl* vtbl;                    // 0x00
    char pad08[0x50 - 0x08];
    IKeywordFormBase keywordForm;      // 0x50
    char pad58[0xe0 - 0x58];
    TESBoundObject* pObjectReference;  // 0xe0
    char padE8[0x100 - 0xe8];
    ExtraDataList* pExtraList;                  // 0x100
};

// Workshop::WorkshopCanScrapRef  // src: PDB 1.10.155
bool Workshop_WorkshopCanScrapRef(TESObjectREFR* arRef, bool aIgnoreInventory)
{
    TESBoundObject* pObject = arRef->pObjectReference;
    bool hasRecipe = false;
    if (pObject == nullptr)
        goto done;

    unsigned char cFormType = pObject->cFormType;
    bool formAllowed;
    switch (cFormType)
    {
    case 29:
    case 35:
    case 43:
        formAllowed = true;
        break;
    default:
        formAllowed = false;
        break;
    }

    bool noProjectile = arRef->vtbl->IsProjectile(arRef) == nullptr;
    bool canHold = TESContainer_ContainerCanHoldForm(arRef->pObjectReference);
    bool inventoryOk = canHold && noProjectile;

    if (WorkshopNoScrapKeyword_DO_pForm != 0)
    {
        if (arRef->keywordForm.HasKeyword(reinterpret_cast<BGSKeyword*>(WorkshopNoScrapKeyword_DO_pForm), nullptr))
            goto done;
    }

    if (aIgnoreInventory)
    {
        if (inventoryOk)
            goto done;
    }
    else if (inventoryOk && !formAllowed)
    {
        goto done;
    }

    hasRecipe = Workshop_HasRecipe(arRef);
    if (!hasRecipe)
    {
        TESBoundObject* bound = arRef->pObjectReference;
        if (bound != nullptr && bound->cFormType == 0x23 && bound->unk158 != 0)
        {
            hasRecipe = true;
            goto done;
        }

        hasRecipe = false;
        if (inventoryOk && !aIgnoreInventory)
            hasRecipe = ExtraDataList_GetExtraData(arRef->pExtraList, 0x35) != nullptr;
    }

done:
    return hasRecipe;
}
}   // namespace ns_Workshop_WorkshopCanScrapRef

// @f4 0x1401f4b90  shared/misc/Workshop.cpp:7848
uint64_t Workshop_FreeBuild();
uint64_t Workshop_ForEachScrapRewardItem_lambda_36dd993d(uint64_t, uint32_t, uint64_t);

uint64_t Workshop_CollectScrapRewards(uint64_t arRef, uint64_t arRewardsA)
{
    uint64_t outputValue1;
    const uint64_t callResult1 = Workshop_FreeBuild();
    if (static_cast<uint8_t>(callResult1) != 0) {
        return callResult1;
    }
    outputValue1 = arRewardsA;
    const uint64_t callResult2 = Workshop_ForEachScrapRewardItem_lambda_36dd993d(arRef, 0, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult2;
}

// @f4 0x1401f4bd0  shared/misc/Workshop.cpp:7655
namespace ns_Workshop_IsScrappingBlocked {
extern void *WorkshopNoScrapKeyword_DO_pForm;
// src: reasoned — dispatches the embedded interface to the current global
// observer.
bool DispatchToCurrentObserver(void *arRef) {
  if (WorkshopNoScrapKeyword_DO_pForm) {
    void *component = static_cast<uint8_t *>(arRef) + 0x50;
    typedef bool (*Dispatch)(void *, void *, uint32_t);
    Dispatch *methods = *static_cast<Dispatch **>(component);
    return methods[1](component, WorkshopNoScrapKeyword_DO_pForm, 0);
  }
  return false;
}
}   // namespace ns_Workshop_IsScrappingBlocked

// @f4 0x1401f4c00  shared/misc/Workshop.cpp:8033
#pragma push_macro("REFERENCE_VIRTUAL_SLOT")
#pragma push_macro("REFERENCE_VIRTUAL_TEN")
namespace ns_Workshop_WorkshopCanCreateRef {

enum FormType : uint8_t { kActorReference = 0x41, kFormList = 0x5e };

class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    bool IsDeleted() const { return (formFlags >> 5) & 1; }

    TESFileArray* formData;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    FormType formType;
};

class TESBoundObject : public TESForm {};



struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const;
};


struct OBJ_REFR {
    __m128 angles;
    __m128 position;
    TESBoundObject* objectReference;
};

#define REFERENCE_VIRTUAL_SLOT(n) virtual void UnmodeledVirtual##n();
#define REFERENCE_VIRTUAL_TEN(n) REFERENCE_VIRTUAL_SLOT(n##0) REFERENCE_VIRTUAL_SLOT(n##1) REFERENCE_VIRTUAL_SLOT(n##2) REFERENCE_VIRTUAL_SLOT(n##3) REFERENCE_VIRTUAL_SLOT(n##4) REFERENCE_VIRTUAL_SLOT(n##5) REFERENCE_VIRTUAL_SLOT(n##6) REFERENCE_VIRTUAL_SLOT(n##7) REFERENCE_VIRTUAL_SLOT(n##8) REFERENCE_VIRTUAL_SLOT(n##9)
class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,
    public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    REFERENCE_VIRTUAL_TEN(0) REFERENCE_VIRTUAL_TEN(1) REFERENCE_VIRTUAL_TEN(2)
    REFERENCE_VIRTUAL_TEN(3) REFERENCE_VIRTUAL_TEN(4) REFERENCE_VIRTUAL_TEN(5)
    REFERENCE_VIRTUAL_TEN(6) REFERENCE_VIRTUAL_TEN(7) REFERENCE_VIRTUAL_TEN(8)
    REFERENCE_VIRTUAL_TEN(9) REFERENCE_VIRTUAL_TEN(10) REFERENCE_VIRTUAL_TEN(11)
    REFERENCE_VIRTUAL_TEN(12) REFERENCE_VIRTUAL_TEN(13) REFERENCE_VIRTUAL_TEN(14)
    REFERENCE_VIRTUAL_TEN(15) REFERENCE_VIRTUAL_TEN(16) REFERENCE_VIRTUAL_TEN(17)
    virtual const Actor* GetActorReference() const;

    TESBoundObject* GetOriginalObjectReference() const;
    TESBoundObject* GetWorkshopBase() const {
        const TESObjectREFR* actorReference = formType == kActorReference ? this : 0;
        return actorReference ? GetOriginalObjectReference() : data.objectReference;
    }

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

#undef REFERENCE_VIRTUAL_TEN
#undef REFERENCE_VIRTUAL_SLOT

class TESContainer {
public:
    static bool ContainerCanHoldForm(const TESForm*);
};
class BGSListForm : public TESForm {
public:
    int GetItemIndex(const TESForm*) const;
};
class TESCondition {
public:
    bool IsTrue(TESObjectREFR* actionRef, TESObjectREFR* targetRef) const;

private:
    TESConditionItem* head;
};
class BGSConstructibleObject : public TESForm, public BGSPickupPutdownSounds, public TESDescription {
public:
    void* pRequiredItemA;
    TESCondition Conditions;
    TESForm* pCreatedItem;
    BGSKeyword* pBenchKeyword;
};

extern TESObjectREFR* pPlayer_2;

namespace Workshop {
BGSConstructibleObject* GetRecipe(unsigned int formID);
unsigned int GetStoredItemCount(const TESForm& item);

// src: PC_PDB_2019 0x1401f4c00
bool WorkshopCanCreateRef(const TESObjectREFR* apWorkshop, const TESObjectREFR& arRef) {
    bool canCreate = false;
    const bool isNotActor = arRef.GetActorReference() == 0;
    if (!TESContainer::ContainerCanHoldForm(arRef.data.objectReference) || !isNotActor) {
        const TESForm* base = arRef.GetWorkshopBase();
        if (base) {
            const BGSConstructibleObject* recipe = GetRecipe(arRef.GetWorkshopBase()->formID);
            if (recipe && !recipe->IsDeleted() && recipe->pCreatedItem &&
                (!apWorkshop || apWorkshop->HasKeyword(recipe->pBenchKeyword, 0)) &&
                (GetStoredItemCount(*base) || recipe->Conditions.IsTrue(pPlayer_2, pPlayer_2))) {
                const TESForm* createdItem = recipe->pCreatedItem;
                canCreate = base == createdItem;
                if (!canCreate && createdItem && createdItem->formType == kFormList) {
                    canCreate = static_cast<const BGSListForm*>(createdItem)->GetItemIndex(base) >= 0;
                }
            }
        }
    }
    return canCreate;
}
}
}   // namespace ns_Workshop_WorkshopCanCreateRef
#pragma pop_macro("REFERENCE_VIRTUAL_SLOT")
#pragma pop_macro("REFERENCE_VIRTUAL_TEN")

// @f4 0x1401f4dd0  shared/misc/Workshop.cpp:7979
namespace ns_Workshop_CanSelectPlacementRef {
struct NiRefObject
{
    virtual void Destroy();
    virtual void DeleteThis();

    volatile long referenceCount;

    void Release()
    {
        uint32_t previous = _InterlockedExchangeAdd(&referenceCount, -1);
        if (((previous - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct WorldReference
{
    const void* vtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t loadFlags;
    uint8_t formType;
    NiRefObject handle;
};


extern ReferenceHandle Workshop_hPlacementItem;
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const ReferenceHandle* handle, WorldReference** result);
bool Workshop_WorkshopCanSelectRef(WorldReference* reference);

struct ResolvedReference
{
    WorldReference* pointer;

    ResolvedReference() : pointer(0) {}

    bool Matches() const
    {
        return pointer && Workshop_WorkshopCanSelectRef(pointer);
    }

    void Release() const
    {
        if (pointer)
            pointer->handle.Release();
    }
};

bool Workshop_CanSelectPlacementRef()
{
    ResolvedReference spref;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&Workshop_hPlacementItem, &spref.pointer);
    ResolvedReference resolved = spref;
    bool result = resolved.Matches();
    resolved.Release();
    return result;
}
}   // namespace ns_Workshop_CanSelectPlacementRef

// @f4 0x1401fa080  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:635
namespace ns_hknpClosestPointFuncs_compoundVsShape_Workshop {
// stand-in: hkVector4 (Havok SIMD vector)
struct hkVector4f {
    hkVector4f() {}
    hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

// stand-in: hkTransform (rotation columns, then the translation)
struct hkTransformf {
    // sets this to the transform from the query space into the instance space (not bound yet)
    void hkTransformf_setMul(const hkTransformf& a, const hkTransformf& b);

    hkVector4f m_col[4];
};

// aTc = aTb * bTc
inline void SetMul(hkTransformf& out, const hkTransformf& aTb, const hkTransformf& bTc)
{
    const __m128 c0 = aTb.m_col[0].m_quad;
    const __m128 c1 = aTb.m_col[1].m_quad;
    const __m128 c2 = aTb.m_col[2].m_quad;
    for (int i = 3; i >= 0; i--) {
        const hkVector4f& b = bTc.m_col[i];
        const __m128 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
        out.m_col[i].m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(c0, b0), _mm_mul_ps(c1, b1)), _mm_mul_ps(c2, b2));
    }
    out.m_col[3].m_quad = _mm_add_ps(out.m_col[3].m_quad, aTb.m_col[3].m_quad);
}

extern const hkVector4f g_vectorfConstants_3_m128_f32_0;   // (1, 1, 1, 1)
extern const hkVector4f g_vectorfConstants_35_m128_f32_0;   // the scale tolerance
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
    hkVector4f m_scale;                  // 40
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
    hkVector4f m_shapeScale;             // 40
    hkVector4f m_shapeScaleOffset;       // 50
};


struct QueryTarget {
    uint64_t q00;                       // 00
    hknpQueryFilterData m_filterData;   // 08
    uint64_t q18;                       // 18
    const hknpShape* m_shape;           // 20
    uint64_t q28;                       // 28
    uint64_t q30;                       // 30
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
    void hknpCollisionQueryDispatcherBase_getClosestPoints(hknpCollisionQueryContext* context, const QueryTarget& target, const hknpShapeQueryInfo& targetInfo,
        const void* query, const void* queryInfo, const void* queryFilterData, const hkTransformf& queryToTarget,
        bool swapped, void* collector);
};

struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcher* m_dispatcher;     // 00
    hknpShapeTagCodec* m_shapeTagCodec;             // 08
};

// src: reasoned name (Havok hknp: the shape query of a static compound shape, run against every instance in use)
void QueryStaticCompoundShapeInstances(hknpCollisionQueryContext* queryContext, const QueryTarget& query, const hknpShapeQueryInfo& queryShapeInfo,
    const void* targetShape, const void* targetShapeFilterData, const void* targetShapeInfo, const hkTransformf& queryToTarget, bool queryAndTargetSwapped,
    void* collector)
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

        QueryTarget childQuery = query;
        childQuery.m_shape = childShape;
        if (queryContext->m_shapeTagCodec)
            queryContext->m_shapeTagCodec->decode(instance.m_shapeTag, 4, queryShapeInfo.m_body, queryShapeInfo.m_rootShape, shape,
                instanceShapeInfo.m_shapeKeyPath.m_key, childShape, &childQuery.m_filterData);

        queryContext->m_dispatcher->hknpCollisionQueryDispatcherBase_getClosestPoints(queryContext, childQuery, instanceShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo,
            queryChildToTarget, queryAndTargetSwapped, collector);
    }
}
}   // namespace ns_hknpClosestPointFuncs_compoundVsShape_Workshop

// @f4 0x1401fa3c0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:694
void hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_Workshop(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);
void hknpClosestPointFuncs_compoundVsShape_Workshop(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);

void hknpClosestPointFuncs_compoundVsCompound_Workshop(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data)
{
    if (source->unknown020->unknown012 > context->unknown012)
        hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_Workshop(object, source, count, context, value, index, flags, mode, data);
    else
        hknpClosestPointFuncs_compoundVsShape_Workshop(object, source, count, context, value, index, flags, mode, data);
}

// @f4 0x1401fb040  shared/misc/Workshop.cpp:213
struct Ref
{
    uint8_t unk00[0x1a];
    uint8_t formType;
};

bool Actor_IsImmobile(Ref* object);
bool Workshop_IsMannequin(Ref* object);

Ref* Workshop_IsTurret_2(Ref* object)
{
    Ref* candidate = 0;

    if (object != 0) {
        candidate = object->formType == 0x41 ? object : 0;
        if (candidate != 0 && Actor_IsImmobile(candidate) && !Workshop_IsMannequin(object))
            return candidate;
    }
    return 0;
}

// @f4 0x1401fb0a0  shared/misc/Workshop.cpp:224
namespace ns_Workshop_IsDamagedTurret {
struct Data
{
    uint8_t unk00[0xd8];
    void*   key; // 0xd8
};

// An embedded evaluator: slot 1 returns a value for a key.
struct Actor
{
    virtual void  unk00();
    virtual float Evaluate(void* key); // slot 1
};

struct Object
{
    uint8_t             unk00[0x58];
    Actor evaluator; // 0x58
};

Object* Workshop_IsTurret();
Data*   BSTSingletonImplicit_ActorValue_QInstance();

// True when the current object's evaluated value is not positive.
bool Workshop_IsDamagedTurret()
{
    Object* object = Workshop_IsTurret();
    if (object)
    {
        Data* data = BSTSingletonImplicit_ActorValue_QInstance();
        if (!(object->evaluator.Evaluate(data->key) > 0.0f))
        {
            return true;
        }
    }
    return false;
}
}   // namespace ns_Workshop_IsDamagedTurret

// @f4 0x1401fb180  shared/misc/Workshop.cpp:252
namespace ns_Workshop_IsDeadActor {
class TESFileArray;
class TESForm : public BaseFormComponent {
public:
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    template <class T> const T* As() const {
        return formType == T::FORM_ID ? static_cast<const T*>(this) : 0;
    }
};
struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }
class TESBoundObject;
class BGSInventoryList;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
    T* operator->() const { return ptr; }
private:
    T* ptr;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,
    public IKeywordFormBase, public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;

    bool HasAliasedObject() const;
    bool IsDead(bool notEssential) const {
        typedef bool (*IsDeadMethod)(const TESObjectREFR*, bool);
        enum { kIsDeadSlot = 0xc0 };
        return (*reinterpret_cast<const IsDeadMethod* const*>(this))[kIsDeadSlot](this, notEssential);
    }
};
class Actor : public TESObjectREFR { public: enum { FORM_ID = 0x41 }; };
namespace Workshop {
const Actor* IsTurret(const TESObjectREFR*);
Actor* GetAshpileActor(TESObjectREFR*);

// src: PC_PDB_2019 0x1401fb180
bool IsDeadActor(const TESObjectREFR* apItem)
{
    bool dead = apItem && apItem->As<Actor>() && apItem->IsDead(true) && !IsTurret(apItem) &&
        !apItem->spExtraList->HasAlias() && !apItem->HasAliasedObject();
    if (!dead && apItem)
        dead = GetAshpileActor(const_cast<TESObjectREFR*>(apItem)) != 0;
    return dead;
}
}
}   // namespace ns_Workshop_IsDeadActor

// @f4 0x1401fb210  shared/misc/Workshop.cpp:264
namespace ns_Workshop_UpdateAttachRefChildrenTransform {
extern "C" {
void* ExtraDataList_GetAttachRefChildren(void* aExtraList);
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void* aHandle, void* aSmartPtrOut);
void* NiObjectNET_GetController(void* aObject, const void* aRTTI);
void NiMatrix3_ToEulerAnglesXYZ(const void* aMatrix, float* aX, float* aY, float* aZ);
void TESObjectREFR_SetAngleOnReference(void* aRef, const void* aAngle);
void TESObjectREFR_SetLocationOnReference(void* aRef, const void* aPos);
void NiAVObject_Update(void* aObject, void* aUpdateData);
}
extern "C" { extern unsigned char BSAttachRefController_ms_RTTI[]; }

struct NiAVObject {
    unsigned char pad[0x30];
    float rotation[9];
    unsigned char pad2[0xc];
    float position[3];
};

// src: PDB 1.10.155 (TESObjectREFR: vtable slots before Get3D, then the handle ref object at +0x20)
struct NiRefObject {
    virtual void Slot000();
    virtual void DeleteThis();
    volatile long refCount;

    long Decrement() { return _InterlockedDecrement(&refCount); }
};

class TESObjectREFR {
public:
    virtual void Slot000(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent(); virtual void Slot005(); virtual void Slot006(); virtual void InitializeData(); virtual void ClearData(); virtual void Load();
    virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast(); virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable();
    virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject(); virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem(); virtual void IsWater();
    virtual void Slot050(); virtual void Slot051(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup(); virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID();
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate(); virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate(); virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent(); virtual void GetFilledSlots(); virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void Predestroy(); virtual void PreModelLoaderQueueing(); virtual void Slot076(); virtual void Slot077(); virtual void IsTalking(); virtual void ForceEditorLocation();
    virtual void Update3DPosition(); virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC(); virtual void GetPreviousDynamicIdleCRCS(); virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer(); virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage(); virtual void GetCurrentScene(); virtual void SetCurrentScene(); virtual void UpdateInDialogue(); virtual void GetExclusiveBranch(); virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue(); virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter(); virtual void GetActorHeightOrRefBound(); virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition(); virtual void UpdateRefLight(); virtual void RemoveItem();
    virtual void AddWornOutfitImpl(); virtual void AddWornItem(); virtual void Slot112(); virtual void Slot113(); virtual void SetEquipStateLocked(); virtual void SendContainerChangedEvent(); virtual void UnequipArmorFromSlot(); virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags(); virtual void AdjustItemWeight(); virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation(); virtual void GetMagicCaster(); virtual void GetMagicTarget(); virtual void IsChild(); virtual void GetTemplateActorBase(); virtual void SetTemplateActorBase(); virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode(); virtual void ClampToGround(); virtual void DetachHavok(); virtual void InitHavok(); virtual void Load3D(); virtual void Release3DRelatedData(); virtual void Set3D(); virtual void ShouldBackgroundClone(); virtual void IsReadyForAttach(); virtual void Slot139();
    virtual NiAVObject* Get3D();

    unsigned char pad[0x18];
    NiRefObject handleRef;
    unsigned char pad2[0xd0];
    ExtraDataList* spExtraList;
};

struct RefHandle { void* value; };
typedef BSSimpleList<RefHandle> RefNode;

struct RefSmartPtr { TESObjectREFR* m_pObject; };

struct NiUpdateData {
    float fTime;
    float pad;
    unsigned long long camA;
    unsigned long long camB;
    unsigned int camC;
};

namespace Workshop {
void UpdateAttachRefChildrenTransform(TESObjectREFR* apRefr);
}

// src: PC_PDB_2019 0x1401fb210
void Workshop::UpdateAttachRefChildrenTransform(TESObjectREFR* apRefr)
{
    RefNode* children = (RefNode*)ExtraDataList_GetAttachRefChildren(apRefr->spExtraList);
    if (children == nullptr)
        return;

    RefNode* node = children;
    while (node != nullptr) {
        RefSmartPtr spchild;
        spchild.m_pObject = nullptr;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&node->m_item, &spchild);
        TESObjectREFR* child = spchild.m_pObject;
        if (child != nullptr) {
            NiAVObject* av = child->Get3D();
            if (av != nullptr) {
                NiUpdateData updateData;
                updateData.fTime = 0.0f;
                updateData.camA = 0;
                updateData.camB = 0;
                updateData.camC = 0;
                void* controller = NiObjectNET_GetController(av, BSAttachRefController_ms_RTTI);
                if (controller != nullptr) {
                    void** controllerVtable = *(void***)controller;
                    ((void (*)(void*, NiUpdateData*))controllerVtable[0x150 / 8])(controller, &updateData);
                }
                NiAVObject_Update(av, &updateData);

                NiPoint3 newangle;
                NiMatrix3_ToEulerAnglesXYZ(&av->rotation, &newangle.x, &newangle.y, &newangle.z);
                TESObjectREFR_SetAngleOnReference(child, &newangle);
                TESObjectREFR_SetLocationOnReference(child, &av->position);
                Workshop::UpdateAttachRefChildrenTransform(child);
            }
        }
        node = node->m_pkNext;
        if (child != nullptr) {
            NiRefObject* ref = &child->handleRef;
            if ((ref->Decrement() & 0x3ff) == 0)
                ref->DeleteThis();
        }
    }
}
}   // namespace ns_Workshop_UpdateAttachRefChildrenTransform

// @f4 0x1401fb340  shared/misc/Workshop.cpp:312
namespace ns_Workshop_QueueUpdateItemPosition {
extern "C" void* TESObjectREFR_GetHandle(void* self, void* out);
extern "C" void AddUnique_BSPointerHandle_TESObjectREFR(void* a, void* b);
extern "C" void* Workshop_UpdatePositionAndMakeStaticItemsA;
extern "C" void* Workshop_UpdatePositionItemsA;

extern "C" void Workshop_QueueUpdateItemPosition(void* arItem, bool flag)
{
    char out;
    if (flag) {
        void* r = TESObjectREFR_GetHandle(arItem, &out);
        AddUnique_BSPointerHandle_TESObjectREFR(&Workshop_UpdatePositionAndMakeStaticItemsA, r);
    } else {
        void* r = TESObjectREFR_GetHandle(arItem, &out);
        AddUnique_BSPointerHandle_TESObjectREFR(&Workshop_UpdatePositionItemsA, r);
    }
}
}   // namespace ns_Workshop_QueueUpdateItemPosition

// @f4 0x1401fb730  shared/misc/Workshop.cpp:361
namespace ns_Workshop_ItemNeedsRepair {
struct Actor;
struct ActorValueInfo;

// ActorValueOwner exposes GetActorValue in virtual slot 1. // src: PDB 1.10.155
struct ActorValueOwner
{
    virtual ~ActorValueOwner() {}
    virtual float GetActorValue(const ActorValueInfo* apValue) { return 0.0f; }
};

// ActorValue singleton holds a pointer to each named value. // src: PDB 1.10.155
struct ActorValue
{
    char pad0[0xd8];
    const ActorValueInfo* pHEALTH;
};

// IsDead lives at slot 0x600/8 of the Actor vtable. // src: reasoned
struct ActorVtbl
{
    char pad0[0x600];
    bool (*IsDead)(Actor* apSelf, bool abIncludeDead);
};

struct Actor
{
    ActorVtbl* vtbl;                    // 0x00
    char pad8[8];                       // 0x08
    uint32_t iFormFlags;                // 0x10
    char pad14[0x58 - 0x14];            // 0x14
    ActorValueOwner actorValueOwner;    // 0x58
};

extern "C"
{
    ActorValue* BSTSingletonImplicit_ActorValue_QInstance(void);
    Actor* Workshop_IsTurret(Actor* apItem);
    bool Workshop_WorkshopCanSelectRef(Actor* apItem);
}

// Workshop::ItemNeedsRepair // src: PDB 1.10.155
bool Workshop_ItemNeedsRepair(Actor* apItem)
{
    Actor* turret = Workshop_IsTurret(apItem);
    bool needsRepair;
    if (turret == nullptr)
        goto notNeeded;
    ActorValue* values = BSTSingletonImplicit_ActorValue_QInstance();
    if (turret->actorValueOwner.GetActorValue(values->pHEALTH) > 0.0f)
        goto notNeeded;
    needsRepair = true;
    goto ready;
notNeeded:
    needsRepair = false;
ready:

    return apItem != nullptr
        && (((unsigned char)(apItem->iFormFlags >> 0x17) & 1) != 0
            || apItem->vtbl->IsDead(apItem, false)
            || needsRepair)
        && Workshop_WorkshopCanSelectRef(apItem) != 0;
}
}   // namespace ns_Workshop_ItemNeedsRepair

// @f4 0x14020f640  shared/misc/Workshop.cpp:6143
namespace ns_Workshop_UpdateMovingStackedItems {
class BSHandleRefObject : public NiRefObject {
public:
  void ReleaseHandleRef() {
    unsigned remaining =
        _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned handle;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {
public:
  BSPointerHandle(const BSPointerHandle &rhs) { handle = rhs.handle; }
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->ReleaseHandleRef();
  }
  NiPointer &operator=(T *other) {
    if (ptr != other) {
      T *old = ptr;
      if (other)
        other->IncRefCount();
      ptr = other;
      if (old)
        old->ReleaseHandleRef();
    }
    return *this;
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  void SetLocationOnReference(const NiPoint3 &);
  void SetAngleOnReferenceZ(float);
  BSPointerHandle<TESObjectREFR> GetHandle();
};
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T> &, NiPointer<T> &);
};
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
// @f4-second-body 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) {
  unsigned bits = aHandle.handle;
  if (bits) {
    unsigned index = bits & 0x1fffff;
    unsigned age = bits & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    spSmartPointerOut = static_cast<T *>(entry.pointer);
    if (!(entry.iHandleEntryBits & 0x4000000) ||
        (entry.iHandleEntryBits & 0x3e00000) != age ||
        (spSmartPointerOut.ptr->m_uiRefCount >> 11) != index) {
      aHandle.handle = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    ReferenceHandles;
extern const __m128 DirectX_g_XMNegateX, DirectX_g_XMIdentityR2;
namespace DirectX {
void XMScalarSinCos(float *, float *, float);
}
struct RotationMatrix {
  __m128 m_pEntry[4];
  static RotationMatrix MakeZRotation(float angle) {
    RotationMatrix matrix;
    float sine, cosine;
    DirectX::XMScalarSinCos(&sine, &cosine, -angle);
    __m128 cs = _mm_unpacklo_ps(_mm_set_ss(cosine), _mm_set_ss(sine));
    matrix.m_pEntry[0] = cs;
    matrix.m_pEntry[1] =
        _mm_mul_ps(_mm_shuffle_ps(cs, cs, 0xe1), DirectX_g_XMNegateX);
    matrix.m_pEntry[2] = DirectX_g_XMIdentityR2;
    matrix.m_pEntry[3] = _mm_set_ps(1, 0, 0, 0);
    return matrix;
  }
};
class NiMatrix3 {
public:
  struct Row {
    __m128 v;
    Row &operator=(__m128 rhs) {
      v = rhs;
      return *this;
    }
    Row &operator=(const Row &rhs) {
      v = rhs.v;
      return *this;
    }
  };
  Row m_pEntry[3];
  bool ToEulerAnglesZYX(float &, float &, float &) const;
  void Set(const RotationMatrix &r) {
    m_pEntry[0] = r.m_pEntry[0];
    m_pEntry[1] = r.m_pEntry[1];
    m_pEntry[2] = r.m_pEntry[2];
  }
};
class NiTransform {
public:
  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
  NiTransform operator*(const NiTransform &) const;
};
struct MovingStackedItem {
  NiPoint3 originalLocation, originalRotation;
  NiTransform childTransform;
  BSPointerHandle<TESObjectREFR> handle;
};
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  bool empty() const { return size == 0; }
  T *begin() { return empty() ? 0 : static_cast<T *>(data); }
  T *end() { return empty() ? 0 : static_cast<T *>(data) + size; }
};
extern BSTArray<MovingStackedItem> Workshop_MovingStackedItemsA;
extern BSTArray<BSPointerHandle<TESObjectREFR>> Workshop_UpdatePositionItemsA;
extern bool Workshop_StackLocationsValid;
extern unsigned AddUnique_BSPointerHandle_TESObjectREFR(BSTArray<BSPointerHandle<TESObjectREFR>> &,
                              const BSPointerHandle<TESObjectREFR> &);
namespace Workshop {
bool IsLocationWithinBuildableArea(const TESObjectREFR &, const NiPoint3 &);
// src: PC_PDB_2019 0x14020f640
void UpdateMovingStackedItems(const TESObjectREFR &arWorkshop,
                              const NiPoint3 &arTransl,
                              float aZRotation) throw() {
  auto first = Workshop_MovingStackedItemsA.begin();
  Workshop_StackLocationsValid = true;
  auto last = Workshop_MovingStackedItemsA.end();
  for (; first != last; ++first) {
    auto &item = *first;
    NiPointer<TESObjectREFR> sprefr;
    ReferenceHandles::GetSmartPointer(item.handle, sprefr);
    if (sprefr.ptr) {
      NiTransform parentTransformWS;
      parentTransformWS.m_Translate.x = arTransl.x;
      parentTransformWS.m_Translate.y = arTransl.y;
      parentTransformWS.m_Translate.z = arTransl.z;
      parentTransformWS.m_fScale = 1.0f;
      parentTransformWS.m_Rotate.Set(RotationMatrix::MakeZRotation(aZRotation));
      NiTransform childTransformWS = parentTransformWS * item.childTransform;
      NiPoint3 itemLoc = {childTransformWS.m_Translate.x,
                          childTransformWS.m_Translate.y,
                          childTransformWS.m_Translate.z};
      float itemRot = 0, y = 0, x = 0;
      childTransformWS.m_Rotate.ToEulerAnglesZYX(itemRot, y, x);
      float angle = itemRot;
      sprefr.ptr->SetLocationOnReference(itemLoc);
      sprefr.ptr->SetAngleOnReferenceZ(angle);
      AddUnique_BSPointerHandle_TESObjectREFR(Workshop_UpdatePositionItemsA, sprefr.ptr->GetHandle());
      if (!IsLocationWithinBuildableArea(arWorkshop, itemLoc))
        Workshop_StackLocationsValid = false;
    }
  }
}
} // namespace Workshop
}   // namespace ns_Workshop_UpdateMovingStackedItems

// @f4 0x14020f8a0  shared/misc/Workshop.cpp:6178
namespace ns_Workshop_PrepareToMoveStackedItem {
extern "C" uint8_t Workshop_StackLocationsValid;
extern "C" void* Workshop_BuildableItemsMap_pTable;
extern "C" uint32_t Workshop_BuildableItemsMap_uiSize;
extern "C" void* Workshop_BuildableItemsMap_pTerminator;

struct TESBoundObject
{
    uint8_t unk00[0x14];
    uint32_t iFormID;
};

struct TableEntry
{
    uint32_t key;
    uint32_t unk04;
    TableEntry* next;
};

struct TESObjectREFR
{
    void** vtable;
    uint8_t unk08[0x12];
    uint8_t cFormType;
    uint8_t unk1b[0xc5];
    TESBoundObject* data_pObjectReference;
};

TESBoundObject* TESObjectREFR_GetOriginalObjectReference(TESObjectREFR* object);
void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t index, int zero);
bool Workshop_ItemHasScrapComponents(TESObjectREFR* object);
bool TESContainer_ContainerCanHoldForm(TESBoundObject* data);
void Workshop_AddMovingStackedItem(TESObjectREFR* object, void* arg, float value);

void Workshop_PrepareToMoveStackedItem(TESObjectREFR& object, void* arParentLocation, float aParentZAngle)
{
    Workshop_StackLocationsValid = 1;

    TESObjectREFR* found = object.cFormType == 0x41 ? &object : 0;
    TESBoundObject* data;
    if (found != 0)
        data = TESObjectREFR_GetOriginalObjectReference(&object);
    else
        data = object.data_pObjectReference;
    uint32_t index = data->iFormID;

    uint32_t local;
    BSCRC32_GenerateCRC_2(&local, index, 0);

    void* table = Workshop_BuildableItemsMap_pTable;
    if (table != 0)
    {
        uint64_t bucket = (uint64_t)(Workshop_BuildableItemsMap_uiSize - 1) & (uint64_t)local;
        TableEntry* entry = (TableEntry*)((char*)table + (bucket << 4));
        if (entry != 0 && entry->next != 0)
        {
            void* sentinel = Workshop_BuildableItemsMap_pTerminator;
            TableEntry* node = entry;
            do
            {
                if (node->key == index)
                    goto foundPath;
                node = node->next;
            } while (node != 0 && node != sentinel);
        }
    }

    if (Workshop_ItemHasScrapComponents(&object))
        goto foundPath;

    bool isNull = ((void* (*)(TESObjectREFR*))object.vtable[0x5a8 / 8])(&object) == 0;
    if (TESContainer_ContainerCanHoldForm(object.data_pObjectReference) && isNull)
        goto foundPath;

    ((void (*)(TESObjectREFR*))object.vtable[0x580 / 8])(&object);
    return;

foundPath:
    Workshop_AddMovingStackedItem(&object, arParentLocation, aParentZAngle);
}
}   // namespace ns_Workshop_PrepareToMoveStackedItem

// @f4 0x14020f9b0  shared/misc/Workshop.cpp:6193
namespace ns_Workshop_PrepareMovingStackedWires {
// src: PDB 1.10.155
struct NiPoint4
{
    float x;
    float y;
    float z;
    float w;
};

// src: PDB 1.10.155
struct NiMatrix3
{
    NiPoint4 m_pEntry[3];
};

// src: PDB 1.10.155
struct NiTransform
{
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// src: PDB 1.10.155
template <int Bits, int Shift>
struct BSUntypedPointerHandle
{
    unsigned int m_handle;
};


// src: PDB 1.10.155
struct BSHandleRefObject : NiRefObject
{
    using NiRefObject::DeleteThis;
};

// src: PDB 1.10.155
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

namespace Workshop
{
    // src: PDB 1.10.155
    struct MovingStackedItem
    {
        NiPoint3 EditItemLoc;
        NiPoint3 EditItemRot;
        __declspec(align(16)) NiTransform ParentOffset;
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
    };
}

// src: PDB 1.10.155
template <class T>
struct BSTArrayConstIterator
{
    const T* pCurrent;
};

// src: PDB 1.10.155
template <class T>
struct BSTArrayIterator : BSTArrayConstIterator<T>
{
};

// src: PDB 1.10.155
struct HandleManager
{
};


// src: PDB 1.10.155
template <class T>
struct NiPointer
{
    T* m_pObject;
};

// src: PDB 1.10.155
template <class Interface>
struct BSPointerHandleSmartPointer : NiPointer<TESObjectREFR>
{
};

// src: PDB 1.10.155
struct EmptySplineFunctor
{
};


extern "C"
{
    extern BSTArray<Workshop::MovingStackedItem, BSTArrayHeapAllocator> Workshop_MovingStackedItemsA;
    extern BSTArray<unsigned __int64, BSTArrayHeapAllocator> Workshop_MovingStackedWiresA;

    // Q14: The lookup writes only its out pointer; its boolean result is independent.
    __declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* handle,
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >& object);
    void SplineUtils_ForEachAttachedSpline_lambda_1f28c847(TESObjectREFR* object, const EmptySplineFunctor& functor);
}

namespace Workshop
{
    void PrepareMovingStackedWires();
}

// src: PC_PDB_2019 0x14020f9b0
void Workshop::PrepareMovingStackedWires()
{
    // src: PDB 1.10.155
    const Workshop::MovingStackedItem* v2;
    TESObjectREFR* m_pObject;
    EmptySplineFunctor arFunc;
    BSTArrayIterator<Workshop::MovingStackedItem> _S106;
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref;
    // Q14: Use the iterator's current pointer as the live range cursor.
    const Workshop::MovingStackedItem*& pBuffer = _S106.pCurrent;

    if (Workshop_MovingStackedWiresA.data != nullptr)
    {
        Workshop_MovingStackedWiresA.Deallocate();
        Workshop_MovingStackedWiresA.size = 0;
    }
    pBuffer = Workshop_MovingStackedItemsA.size == 0 ? nullptr : static_cast<const Workshop::MovingStackedItem*>(Workshop_MovingStackedItemsA.data);
    if (Workshop_MovingStackedItemsA.size == 0)
        v2 = nullptr;
    else
        v2 = static_cast<const Workshop::MovingStackedItem*>(Workshop_MovingStackedItemsA.data) + Workshop_MovingStackedItemsA.size;
    for (; pBuffer != v2; ++pBuffer)
    {
        spref.m_pObject = nullptr;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&pBuffer->hRef, spref);
        m_pObject = spref.m_pObject;
        SplineUtils_ForEachAttachedSpline_lambda_1f28c847(spref.m_pObject, arFunc);
        if (m_pObject != nullptr)
        {
            BSHandleRefObject* handleRef = m_pObject;
            if ((_InterlockedDecrement(reinterpret_cast<long*>(&handleRef->m_uiRefCount)) & 0x3FF) == 0)
                handleRef->DeleteThis();
        }
    }
}
}   // namespace ns_Workshop_PrepareMovingStackedWires

// @f4 0x14020fa80  shared/misc/Workshop.cpp:6201
namespace ns_Workshop_lambda_1f28c847_operator_call {
extern "C" void* TESObjectREFR_GetHandle(void* self, void* out);
extern "C" void AddUnique_BSPointerHandle_TESObjectREFR(void* a, void* b);
extern "C" char Workshop_MovingStackedWiresA;

struct Cls {
    void* vtable;
};

extern "C" uint32_t Workshop_lambda_1f28c847_operator_call(Cls* self, void* arg)
{
    void* local;
    void* result = TESObjectREFR_GetHandle(arg, &local);
    AddUnique_BSPointerHandle_TESObjectREFR(&Workshop_MovingStackedWiresA, result);
    void** vtbl = *reinterpret_cast<void***>(arg);
    typedef void (*Fn)(void*);
    Fn fn = reinterpret_cast<Fn>(vtbl[0x580 / 8]);
    fn(arg);
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_1f28c847_operator_call

// @f4 0x14020fad0  shared/misc/Workshop.cpp:6201
namespace ns_Workshop_lambda_1f28c847_helper_func_cdecl {
extern "C" void* TESObjectREFR_GetHandle(void* self, void* out);
extern "C" void AddUnique_BSPointerHandle_TESObjectREFR(void* a, void* b);
extern "C" char Workshop_MovingStackedWiresA;


extern "C" uint32_t Workshop_lambda_1f28c847_helper_func_cdecl(TESObjectREFR* self)
{
    void* local;
    void* result = TESObjectREFR_GetHandle(self, &local);
    AddUnique_BSPointerHandle_TESObjectREFR(&Workshop_MovingStackedWiresA, result);
    void** vtable = *reinterpret_cast<void***>(self);
    typedef void (*Fn)(void*);
    Fn fn = reinterpret_cast<Fn>(vtable[0xB0]);
    fn(self);
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_1f28c847_helper_func_cdecl

// @f4 0x14020fb20  shared/misc/Workshop.cpp:6218
namespace ns_Workshop_CheckStackItem {

class TESBoundObject;
struct TESObjectREFR
{
    char pad00[0x20];
    RefBase ref;      // 0x20 (embedded, own vptr)
    char pad30[0xe0 - 0x30];
    TESBoundObject* data_pObjectReference;            // 0xe0
};

struct Handle;
struct Manager;

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(Handle* handle, TESObjectREFR** out);
bool TESContainer_ContainerCanHoldForm(void* component);
bool Workshop_ItemCanBeMoved(TESObjectREFR* object);
bool HasSnapPoints(Manager* self);
bool TESObjectREFR_IsSpline(Manager* self);
void TESObjectREFR_SetLinkedRef(Manager* self, TESObjectREFR* object, void* data);

extern void* WorkshopStackedItemParentObject_pForm;

static inline void* QueryTarget(TESObjectREFR* object)
{
    // virtual slot 0x5a8 / 8 on the object's primary vtable
    return (*(void* (***)(TESObjectREFR*))object)[0x5a8 / 8](object);
}

struct Manager
{
    void Workshop_CheckStackItem(Handle* handle, bool force);
};

void Manager::Workshop_CheckStackItem(Handle* arParent, bool aIgnoreSnapPoints)
{
    TESObjectREFR* spparent = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(arParent, &spparent);
    TESObjectREFR* object = spparent;
    if (object)
    {
        bool noTarget = QueryTarget(object) == 0;
        if ((!TESContainer_ContainerCanHoldForm(object->data_pObjectReference) || !noTarget) && Workshop_ItemCanBeMoved(object)
            && (aIgnoreSnapPoints || !HasSnapPoints(this)) && !TESObjectREFR_IsSpline(this) && WorkshopStackedItemParentObject_pForm)
        {
            TESObjectREFR_SetLinkedRef(this, object, WorkshopStackedItemParentObject_pForm);
        }
        RefBase* ref = &object->ref;
        if ((_InterlockedExchangeAdd((long*)&ref->refCount, -1) - 1 & 0x3ff) == 0)
            ref->Destroy();
    }
}
}   // namespace ns_Workshop_CheckStackItem

// @f4 0x1402121a0  shared/misc/Workshop.cpp:7302
namespace ns_Workshop_lambda_251a9a04_operator_call {
// TESDataHandler::ForEachFormOfType<<lambda_cc0c30fc9b1ae766fd9f33bf5711b2fa>>
extern "C" void TESDataHandler_ForEachFormOfType_lambda_cc0c30fc(void* aHandler, int aFormType, void* aFunctor);
// BGSListForm::ForEachInList<<lambda_251a9a0428dea41ea9ddd4e3921f872e>>
extern "C" void BGSListForm_ForEachInList_lambda_251a9a04(void* aList, void* aFunctor);

extern "C" unsigned __int64 BSTSingletonSDMBase_pinstanceS_TESDataHandler;

struct TESFormLike {
    void* vftable;
    void* sourceFiles;
    char pad_10[0xa];
    unsigned char formType;  // +0x1a
};

struct LambdaClosure {
    unsigned char* retVal;  // +0x0  the outer result flag
    void* container;        // +0x8  captured array/list container
};

struct FormFunctor {
    void* pElements;       // +0x0  first element of the form array
};

struct RetValFunctor {
    unsigned char* retVal;  // +0x0  local result slot
    void* context;         // +0x8  captured context pointer
};

// <lambda_251a9a0428dea41ea9ddd4e3921f872e>::operator()  // src: PC_PDB_2019 0x1402121a0
bool Workshop_lambda_251a9a04_operator_call(LambdaClosure* self, TESFormLike* apForm)
{
    if (apForm != nullptr)
    {
        int cFormType = apForm->formType;
        switch (cFormType)
        {
        case 4:
        {
            FormFunctor* container = (FormFunctor*)self->container;
            if (apForm != container->pElements)
            {
                RetValFunctor functor;
                functor.retVal = reinterpret_cast<unsigned char*>(&apForm);
                functor.context = self->retVal;
                TESDataHandler_ForEachFormOfType_lambda_cc0c30fc((void*)BSTSingletonSDMBase_pinstanceS_TESDataHandler, COBJ_ID, &functor);
            }
            break;
        }
        case 0x5e:
        {
            unsigned char localResult = 0;
            RetValFunctor functor;
            functor.retVal = &localResult;
            functor.context = self->container;
            BGSListForm_ForEachInList_lambda_251a9a04(apForm, &functor);
            *self->retVal |= localResult;
            break;
        }
        }
    }

    return *self->retVal == 0;
}
}   // namespace ns_Workshop_lambda_251a9a04_operator_call

// @f4 0x140212270  shared/misc/Workshop.cpp:7317
namespace ns_Workshop_lambda_cc0c30fc_operator_call {
// src: reasoned (a form: flag bit 5 at 0x10 marks it deleted)
struct BGSKeyword
{
    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }

    uint8_t  unk00[0x10];
    uint32_t iFormFlags; // 0x10
};

// src: reasoned (the player data: the current form at 0xC10)
struct Player
{
    uint8_t         unk000[0xC10];
    BGSKeyword* current; // 0xC10
};

Player* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
bool              Workshop_WorkshopCanShowRecipe(void* reference, BGSKeyword* form);

// src: reasoned (the search: the form looked for, and where to record a hit)
struct Search
{
    int32_t Workshop_lambda_cc0c30fc_operator_call(void* reference);

    BGSKeyword** form;  // 0x00
    bool*            found; // 0x08
};

// Records a hit when the reference matches the form (or any form, when it is the player's current one). Always continues.
int32_t Search::Workshop_lambda_cc0c30fc_operator_call(void* apCObjForm)
{
    if (*form && !(*form)->IsDeleted())
    {
        Player* player = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
        if (Workshop_WorkshopCanShowRecipe(apCObjForm, player->current == *form ? NULL : *form))
            *found = true;
    }
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_cc0c30fc_operator_call

// @f4 0x140212650  shared/misc/Workshop.cpp:7468
namespace ns_Workshop_GetWorkshopContainer {
class BGSKeyword;
class TESObjectREFR;

struct TESBoundObject {
    void* vtable;
    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class NiRefObject {
public:
    virtual void Slot0();
    virtual void DeleteThis();
    uint32_t m_uiRefCount;
};

class TESFileArray;
class TESObjectCELL;
class TESObjectREFR {
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* keyword);

    void* vtable;
    TESFileArray* SourceFiles_pArray;
    void* field10;
    void* field18;
    NiRefObject refPart;
    void* field30;
    void* field38;
    void* field40;
    void* field48;
    void* field50;
    void* field58;
    void* field60;
    void* pSinksA_pBuffer;
    void* field70;
    void* field78;
    void* pPendingRegistersA_pBuffer;
    void* field88;
    void* field90;
    void* pPendingUnregistersA_pBuffer;
    void* fielda0;
    void* fielda8;
    void* fieldb0;
    TESObjectCELL* pParentCell;
    void* fieldc0;
    void* fieldc8;
    void* fieldd0;
    void* fieldd8;
    TESBoundObject* baseForm;
};

struct SmartPtr {
    TESObjectREFR* ptr;
};

extern BGSKeyword* Workshop_WorkshopContainerLinkKeyword_pForm;
bool ResolveHandle(const uint32_t* handle, SmartPtr& out);
const uint32_t* TESObjectREFR_GetHandle(TESObjectREFR* ref, uint32_t* handle);

// Workshop_GetWorkshopContainer: points out at the reference's linked reference, or at its own handle for one form type.
void Workshop_GetWorkshopContainer(TESObjectREFR& self, SmartPtr& arspOutWorkshopCont)
{
    if (self.baseForm->cFormType == 0x1f) {
        uint32_t handle;
        const uint32_t* h = TESObjectREFR_GetHandle(&self, &handle);
        ResolveHandle(h, arspOutWorkshopCont);
        return;
    }
    TESObjectREFR* linked = self.GetLinkedRef(Workshop_WorkshopContainerLinkKeyword_pForm);
    TESObjectREFR* old = arspOutWorkshopCont.ptr;
    if (old != linked) {
        if (linked) _InterlockedIncrement((long*)&linked->refPart.m_uiRefCount);
        arspOutWorkshopCont.ptr = linked;
        if (old) {
            NiRefObject* part = &old->refPart;
            if (((uint32_t)_InterlockedExchangeAdd((long*)&part->m_uiRefCount, -1) - 1 & 0x3ff) == 0)
                part->DeleteThis();
        }
    }
}
}   // namespace ns_Workshop_GetWorkshopContainer

// @f4 0x140212850  shared/misc/Workshop.cpp:7512
namespace ns_Workshop_lambda_9f4fa36a_operator_call {

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

namespace BSCRC32
{
// src: PC_PDB_2019 0x141b107a0
void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 0x14014f2a0
class TESContainer
{
public:
    static bool ContainerCanHoldForm(const TESForm* apForm);
};

// src: PC_PDB_2019 0x140243fc0
template <unsigned int N>
class BGSTypedKeywordValueArray
{
public:
    bool HasKeyword(BGSKeyword* apKeyword) const;

    void* pArray;
    unsigned int uiSize;
};


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};

// src: PC_PDB_2019 (class layout: arrayOfForms at +0x20)
class BGSListForm : public TESForm
{
public:
    BSTArray<TESForm*> arrayOfForms;
};

// src: PC_PDB_2019 (class layouts)


struct ConstructibleObjectData
{
    unsigned short usNumConstructed;
    unsigned short WorkshopPriority;
};

class BGSConstructibleObject : public TESForm, public BGSPickupPutdownSounds, public TESDescription
{
public:
    void* pRequiredItemA;                                  // +0x50
    TESConditionItem* Conditions;                                      // +0x58
    TESForm* pCreatedItem;                                 // +0x60
    BGSKeyword* pBenchKeyword;                             // +0x68
    ConstructibleObjectData Data;                       // +0x70
    BGSTypedKeywordValueArray<9> FilterKeywordA;           // +0x78
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, akKey, 0);
        return uiHash;
    }
};


template <class Entry>
struct BSTScatterTableHeapAllocator
{
    void* pHeap;
    Entry* pEntries;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
    typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    struct NoOpPreviousValueFunctor
    {
    };

    template <class PreviousValueFunctor>
    bool SetAt(Entry* apEntries, unsigned int auiHash, const Key& akKey, const Value& akValue, PreviousValueFunctor& arFunctor);

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    const Entry* pSentinel;
    typename Traits::AllocatorType kAllocator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    __forceinline void SetAt(Key akKey, Value akValue)
    {
        const unsigned int uiHash = typename Traits::HashPolicyType()(akKey);
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor kFunctor;
        while (!BSTScatterTableKernel<Traits>::SetAt(this->kAllocator.pEntries, uiHash, akKey, akValue, kFunctor))
            Rehash();
    }

    __forceinline void Insert(const Key& akKey, Value akValue)
    {
        const unsigned int uiHash = typename Traits::HashPolicyType()(akKey);
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor kFunctor;
        while (!BSTScatterTableKernel<Traits>::SetAt(this->kAllocator.pEntries, uiHash, akKey, akValue, kFunctor))
            Rehash();
    }

private:
    void Rehash();
};

template <class Key, class Value>
struct BSTDefaultScatterTable
{
    typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > Table;
};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap : public Table<Key, Value>::Table
{
};

// The two created-item -> recipe maps the workshop builds (names unknown).
extern BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> Workshop_ScrappableItemsMap_at_8;
extern BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> Workshop_BuildableItemsMap_at_8;

// src: reasoned name (form type of BGSListForm)
const unsigned char kFormType_BGSListForm = 0x5e;

// <lambda_2d05d3c4a723e7b941bfcf93fc91bcfe>: compiled out of line at 0x140212a90.
struct lambda_2d05d3c4a723e7b941bfcf93fc91bcfe
{
    bool& scrappable;
    BGSConstructibleObject*& precipe;

    BSContainer::ForEachResult Workshop_lambda_2d05d3c4_operator_call(TESForm* apForm) const;
};

// <lambda_9f4fa36a795b03867aa439c5b8cce08c> (by-reference capture of the filter keyword)
struct lambda_9f4fa36a795b03867aa439c5b8cce08c
{
    BGSKeyword* const& rpFilterKeyword;

    BSContainer::ForEachResult operator()(TESForm* apForm) const;
};

// src: PC_PDB_2019 0x140212850
BSContainer::ForEachResult lambda_9f4fa36a795b03867aa439c5b8cce08c::operator()(TESForm* apForm) const
{
    BGSConstructibleObject* precipe = static_cast<BGSConstructibleObject*>(apForm);
    if (precipe && !static_cast<bool>((precipe->iFormFlags >> 5) & 1))
    {
        TESForm* pCreatedItem = precipe->pCreatedItem;
        if (pCreatedItem)
        {
            bool scrappable = rpFilterKeyword ? precipe->FilterKeywordA.HasKeyword(rpFilterKeyword) : false;
            if (pCreatedItem->cFormType == kFormType_BGSListForm)
            {
                lambda_2d05d3c4a723e7b941bfcf93fc91bcfe kFunctor = { scrappable, precipe };
                BGSListForm* pList = static_cast<BGSListForm*>(pCreatedItem);
                for (TESForm* pForm : pList->arrayOfForms)
                {
                    if (kFunctor.Workshop_lambda_2d05d3c4_operator_call(pForm) == BSContainer::kStop)
                        break;
                }
            }
            else if (scrappable)
            {
                unsigned int uiRecipeID = precipe->iFormID;
                unsigned int uiFormID = pCreatedItem->iFormID;
                Workshop_ScrappableItemsMap_at_8.Insert(uiFormID, uiRecipeID);
            }
            else if (!TESContainer::ContainerCanHoldForm(pCreatedItem))
            {
                unsigned int uiRecipeID = precipe->iFormID;
                unsigned int uiFormID = pCreatedItem->iFormID;
                Workshop_BuildableItemsMap_at_8.Insert(uiFormID, uiRecipeID);
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_Workshop_lambda_9f4fa36a_operator_call

// @f4 0x140212a90  shared/misc/Workshop.cpp:7526
namespace ns_Workshop_lambda_2d05d3c4_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object2* m0; // +0x0
    Object4* m8; // +0x8
};

struct Object2
{
    unsigned char m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x14];
    int m14; // +0x14
};

struct Object4
{
    Object5* m0; // +0x0
};

struct Object5
{
    uint8_t pad0[0x14];
    int m14; // +0x14
};

extern unsigned char Workshop_ScrappableItemsMap_at_8[];
extern unsigned char Workshop_BuildableItemsMap_at_8[];
extern void* Workshop_ScrappableItemsMap_pTable;
extern void* Workshop_BuildableItemsMap_pTable;
unsigned char BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton(void*, void*, int, void*, void*, void*);
void BSTScatterTableBase_Rehash_BGSAnimationSubGraphDataSingleton(void*);
unsigned char TESContainer_ContainerCanHoldForm(Object3*);
void BSCRC32_GenerateCRC_2(void*, int, int);

int Workshop_lambda_2d05d3c4_operator_call(Object* apArg1, Object3* apArg2)
{
    int tmp;
    int tmp2;
    int tmp3;
    char tmp4;
    unsigned __int64 value10 = (unsigned __int64)apArg2;
    if (apArg2 != 0)
    {
        if (apArg1->m0->m0 != 0)
        {
            Object5* value2 = apArg1->m8->m0;
            tmp = apArg2->m14;
            int value3 = apArg2->m14;
            tmp3 = value2->m14;
            BSCRC32_GenerateCRC_2(&tmp2, value3, 0);
            int value4 = tmp2;
            if ((BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton(Workshop_ScrappableItemsMap_at_8, Workshop_ScrappableItemsMap_pTable, tmp2, &tmp, &tmp3, &tmp4)) != 0)
            {
                return BSContainer::Continue;
            }
            do
            {
                BSTScatterTableBase_Rehash_BGSAnimationSubGraphDataSingleton(Workshop_ScrappableItemsMap_at_8);
            } while ((BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton(Workshop_ScrappableItemsMap_at_8, Workshop_ScrappableItemsMap_pTable, value4, &tmp, &tmp3, &tmp4)) == 0);
            return BSContainer::Continue;
        }
        unsigned __int64 value9 = (unsigned __int64)apArg2;
        if (TESContainer_ContainerCanHoldForm(apArg2) == 0)
        {
            Object5* value6 = apArg1->m8->m0;
            tmp = apArg2->m14;
            int value7 = apArg2->m14;
            tmp3 = value6->m14;
            BSCRC32_GenerateCRC_2(&tmp2, value7, 0);
            int value8 = tmp2;
            if ((BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton(Workshop_BuildableItemsMap_at_8, Workshop_BuildableItemsMap_pTable, tmp2, &tmp, &tmp3, &tmp4)) == 0)
            {
                do
                {
                    BSTScatterTableBase_Rehash_BGSAnimationSubGraphDataSingleton(Workshop_BuildableItemsMap_at_8);
                } while ((BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton(Workshop_BuildableItemsMap_at_8, Workshop_BuildableItemsMap_pTable, value8, &tmp, &tmp3, &tmp4)) == 0);
            }
            value9 = value8;
        }
        value10 = value9;
    }
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_2d05d3c4_operator_call

// @f4 0x140212c30  shared/misc/Workshop.cpp:7555
namespace ns_Workshop_ClearItemRecipeMaps {
template <class Key> struct BSTScatterTableDefaultHashPolicy;
template <class Key, class Value, class Storage, class Hash, class Allocator, unsigned int Minimum>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
};

template <class Traits> class BSTScatterTableKernel {
public:
    static void NoOpFunctor(const typename Traits::KeyType& key, const typename Traits::ValueType& value);
};

struct RecipeMapEntry {
    unsigned int itemID;
    unsigned int recipeID;
    RecipeMapEntry* next;
};

typedef BSTScatterTableKernel<BSTScatterTableTraits<
    unsigned int, unsigned int, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage>>,
    8>> RecipeMapKernel;

struct RecipeMap {
    unsigned char allocatorState[12];
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int nextFree;
    const RecipeMapEntry* endOfChain;
    unsigned char allocatorPadding[8];
    RecipeMapEntry* entries;

    void ResetFreeEntries() {
        freeCount = capacity;
        nextFree = capacity;
    }
};

extern "C" RecipeMap Workshop_ScrappableItemsMap;
extern "C" RecipeMap Workshop_BuildableItemsMap;

namespace Workshop {
// src: PC_PDB_2019 0x140212c30
void ClearItemRecipeMaps() {
    RecipeMapEntry* entry = Workshop_ScrappableItemsMap.entries;
    if (entry) {
        for (unsigned int remaining = Workshop_ScrappableItemsMap.capacity; remaining; ++entry) {
            --remaining;
            if (entry->next) {
                RecipeMapKernel::NoOpFunctor(entry->itemID, entry->recipeID);
                entry->next = nullptr;
            }
        }
    } else {
        Workshop_ScrappableItemsMap.capacity = 0;
    }
    Workshop_ScrappableItemsMap.ResetFreeEntries();

    entry = Workshop_BuildableItemsMap.entries;
    if (entry) {
        for (unsigned int remaining = Workshop_BuildableItemsMap.capacity; remaining; ++entry) {
            --remaining;
            if (entry->next) {
                RecipeMapKernel::NoOpFunctor(entry->itemID, entry->recipeID);
                entry->next = nullptr;
            }
        }
    } else {
        Workshop_BuildableItemsMap.capacity = 0;
    }
    Workshop_BuildableItemsMap.ResetFreeEntries();
}
}
}   // namespace ns_Workshop_ClearItemRecipeMaps

// @f4 0x140212d50  shared/misc/Workshop.cpp:7576
namespace ns_Workshop_lambda_1ffa9604_operator_call {
struct Context;

extern Context* Workshop_WorkshopKeyword_pForm;

struct TESObjectREFR
{
    virtual void unk00();
    virtual bool Accepts(Context* context, void* unk) throw(); // slot 1
};

struct Item
{
    uint8_t          unk00[0x50];
    TESObjectREFR filter; // 0x50
};

struct List;

Item** BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(List* list) throw(); // reserves a slot

struct Collector
{
    uint32_t Workshop_lambda_1ffa9604_operator_call(Item* item);

    List* list; // 0x00
};

// Adds the item to the list when its filter accepts the current context; always returns 1.
uint32_t Collector::Workshop_lambda_1ffa9604_operator_call(Item* apRef)
{
    if (Workshop_WorkshopKeyword_pForm && apRef->filter.Accepts(Workshop_WorkshopKeyword_pForm, NULL))
    {
        Item** slot = BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(list);
        if (slot)
        {
            *slot = apRef;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_1ffa9604_operator_call

// @f4 0x140212dc0  shared/misc/Workshop.cpp:7585
void TESObjectCELL_ForEachReference_lambda_1ffa9604(void*, void*);

int Workshop_lambda_d67039b4_operator_call(void* apArg1, void* apArg2)
{
    TESObjectCELL_ForEachReference_lambda_1ffa9604(apArg2, *(void**)apArg1);
    return 1;
}

// @f4 0x140212e10  shared/misc/Workshop.cpp:7604
namespace ns_Workshop_lambda_3f2169cc_operator_call {
struct Form;

// Four floats on a 16-byte boundary, the last one unused.
union AlignedPoint
{
    __m128 quad;
    struct
    {
        float x;
        float y;
        float z;
        float w;
    } lanes;
};

// The interface the reference carries at +0x50.
struct KeywordHolder
{
    virtual ~KeywordHolder();
    virtual bool HasKeyword(Form* keyword, unsigned int data);
};

class TESFileArray;
class TESObjectCELL;
struct TESObjectREFR
{
    void* unk00;
    TESFileArray* SourceFiles;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    KeywordHolder keywords;
    void* unk58;
    void* mLock;
    void* pSinksA_pBuffer;
    void* unk70;
    void* unk78;
    void* pPendingRegistersA_pBuffer;
    void* unk88;
    void* unk90;
    void* pPendingUnregistersA_pBuffer;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    TESObjectCELL* pParentCell;
    void* unkC0;
    void* unkC8;
    __m128 position;
};

extern Form* Workshop_WorkshopKeyword_pForm;

bool Workshop_IsReferenceWithinBuildableArea(TESObjectREFR* reference, void* filter);

// The state a search for the closest matching reference keeps between calls.
struct ClosestReferenceSearch
{
    const Point3* origin;
    float* closestDistanceSquared;
    void* filter;
    TESObjectREFR** closest;

    int Workshop_lambda_3f2169cc_operator_call(TESObjectREFR* reference);
};

// Keeps the reference if it carries the keyword, is closer than the closest so far and passes the filter.
int ClosestReferenceSearch::Workshop_lambda_3f2169cc_operator_call(TESObjectREFR* apTestWorkshopRef)
{
    Form* keyword = Workshop_WorkshopKeyword_pForm;
    if (keyword && apTestWorkshopRef->keywords.HasKeyword(keyword, 0))
    {
        AlignedPoint point;
        point.lanes.x = origin->x;
        point.lanes.y = origin->y;
        point.lanes.z = origin->z;
        __m128 offset = _mm_sub_ps(apTestWorkshopRef->position, point.quad);
        offset = _mm_mul_ps(offset, offset);
        __m128 rest = _mm_shuffle_ps(offset, offset, 0x99);
        offset = _mm_add_ss(offset, rest);
        rest = _mm_shuffle_ps(rest, rest, 0x55);
        offset = _mm_add_ss(offset, rest);
        float distanceSquared = _mm_cvtss_f32(offset);
        if (!(distanceSquared >= *closestDistanceSquared) && Workshop_IsReferenceWithinBuildableArea(apTestWorkshopRef, filter))
        {
            *closestDistanceSquared = distanceSquared;
            *closest = apTestWorkshopRef;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_3f2169cc_operator_call

// @f4 0x140212f10  shared/misc/Workshop.cpp:7621
struct PackageForm {
    void* GetLinked() const { return (flags & 1) ? 0 : linked; }

    uint8_t unk00[0x40];
    uint8_t flags;
    uint8_t unk41[0x87];
    void* linked;
};

void TESObjectCELL_ForEachReference_lambda_3f2169cc(PackageForm* form, void* data);

struct MatchContext {
    PackageForm** target;
    void* data;
};

// Visitor: handles form when it links to the same thing as the target; always continues.
uint32_t Workshop_lambda_1b331e43_operator_call(MatchContext* context, PackageForm* form) {
    if (form->GetLinked() == (*context->target)->GetLinked()) {
        TESObjectCELL_ForEachReference_lambda_3f2169cc(form, context->data);
    }
    return 1;
}

// @f4 0x140212f80  shared/misc/Workshop.cpp:7852
namespace ns_Workshop_lambda_36dd993d_operator_call {
struct Arg;
struct Target;
void Workshop_AggregateItemAndCount_TESBoundObject(Target* target);

struct Holder {
    Target* target;
};

// Handles the target when the flag is set; always continues.
int Workshop_lambda_36dd993d_operator_call(Holder* holder, Arg* arItem, int aCount)
{
    if (aCount)
        Workshop_AggregateItemAndCount_TESBoundObject(holder->target);
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_36dd993d_operator_call

// @f4 0x140212fb0  shared/misc/Workshop.cpp:7888
extern "C" {
void BSReadWriteLock_LockForRead(void*);
void BSReadWriteLock_UnlockRead(void*);
void* TESObjectREFR_HasContainer(void*);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_36a0db9a(void*, void*);
void TESObjectREFR_AddInventoryItem(void*, void*, void*, uint32_t, void*, void*, void*);
extern void* pPlayer_2;
}

struct ReadLockGuard {
    void* lock;
    ReadLockGuard(void* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

struct FormBase {
    uint8_t pad0[0x1a];
    uint8_t formType;
};

struct InvItem {
    FormBase* object;
    void* stack;
};

struct InvArray {
    InvItem* data;
    uint32_t cap;
    uint32_t pad;
    uint32_t size;

    bool empty() const { return size == 0; }
    InvItem* begin() const { return empty() ? 0 : data; }
    InvItem* end() const { return empty() ? 0 : data + size; }
};

struct InvList {
    uint8_t pad0[0x58];
    InvArray items;
    uint8_t pad70[0x8];
    uint64_t rwLock;
};

struct RefrObj {
    uint8_t pad0[0xe0];
    FormBase* baseObj;
    uint8_t padE8[0x10];
    InvList* invList;
};

struct ContainerClosure {
    void* scratch;
    FormBase*** foundPtr;
};

struct SmartPtrArg {
    void* ptr;
    SmartPtrArg() : ptr(0) {}
    SmartPtrArg(const SmartPtrArg& o) : ptr(o.ptr) {}
};

extern "C" void Workshop_FindAndRemoveHolotapeFromTerminal(RefrObj* self) {
    if (self->baseObj->formType != 0x37) {
        return;
    }

    FormBase* found = 0;
    {
        FormBase** foundPtr = &found;
        InvList* inv = self->invList;
        if (inv) {
            ReadLockGuard guard(&inv->rwLock);
            InvItem* it = inv->items.begin();
            InvItem* end = inv->items.end();
            if (it != end) {
                FormBase* obj = it->object;
                if (obj && obj->formType == 0x32) {
                    *foundPtr = obj;
                }
            }
        } else {
            void* cont = TESObjectREFR_HasContainer(self);
            if (cont) {
                void* scratch = BGSInventoryItem_GetScratchItem();
                ContainerClosure closure;
                closure.scratch = scratch;
                closure.foundPtr = &foundPtr;
                TESContainer_ForEachContainerObject_lambda_36a0db9a(cont, &closure);
            }
        }
    }

    if (found) {
        SmartPtrArg extra;
        TESObjectREFR_AddInventoryItem(pPlayer_2, found, &extra, 1, 0, 0, 0);
    }
}

// @f4 0x1402190a0  shared/misc/Workshop.cpp:12951
namespace ns_Workshop_lambda_e8f54d4d_operator_call {
struct Target;
void Workshop_HandleUnsupportedItem(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int Workshop_lambda_e8f54d4d_operator_call(Target** slot)
{
    Workshop_HandleUnsupportedItem(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_e8f54d4d_operator_call

// @f4 0x1402190d0  shared/misc/Workshop.cpp:12969
namespace ns_Workshop_lambda_d513ff40_operator_call {
extern "C" void bhkNPCollisionObject_GetAabb(void* self, void* out);

struct Bounds {
    __m128 min;
    __m128 max;
};

extern "C" int32_t Workshop_lambda_d513ff40_operator_call(void** self, void* apColObj)
{
    Bounds bodyAabb;
    bhkNPCollisionObject_GetAabb(apColObj, &bodyAabb);
    Bounds* target = reinterpret_cast<Bounds*>(*self);
    target->min = _mm_min_ps(target->min, bodyAabb.min);
    target->max = _mm_max_ps(target->max, bodyAabb.max);
    return BSVisit::Continue;
}
}   // namespace ns_Workshop_lambda_d513ff40_operator_call

// @f4 0x140219a50  shared/misc/Workshop.cpp:13210
uint64_t ExtraDataList_IsPowerLink(uint64_t, uint32_t);
uint64_t ExtraDataList_AddPowerLink(uint64_t, uint64_t, uint32_t);
class DispatchInterface_56 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

void Workshop_lambda_292d6e88_operator_call(uint64_t self, uint64_t apEndPoint)
{
    if (!(apEndPoint == 0)) {
        const uint64_t value131 = *reinterpret_cast<const uint64_t*>(self);
        const uint32_t value161 = *reinterpret_cast<const uint32_t*>(value131 + 0x14);
        const uint32_t value191 = *reinterpret_cast<const uint32_t*>(apEndPoint + 0x14);
        if (!(value191 != value161)) {
            const uint64_t value241 = *reinterpret_cast<const uint64_t*>(self + 0x8);
            const uint64_t value281 = *reinterpret_cast<const uint64_t*>(value131 + 0x100);
            const uint64_t value351 = *reinterpret_cast<const uint64_t*>(value241);
            const uint32_t value381 = *reinterpret_cast<const uint32_t*>(value351 + 0x14);
            const uint64_t callResult411 = ExtraDataList_IsPowerLink(value281, value381);
            if (!(static_cast<uint8_t>(callResult411) != 0)) {
                const uint64_t value501 = *reinterpret_cast<const uint64_t*>(self + 0x8);
                const uint64_t value541 = *reinterpret_cast<const uint64_t*>(self);
                const uint64_t value601 = *reinterpret_cast<const uint64_t*>(value501);
                const uint64_t value631 = *reinterpret_cast<const uint64_t*>(value541 + 0x100);
                ExtraDataList_AddPowerLink(value631, value601, 0);
                const uint64_t value751 = *reinterpret_cast<const uint64_t*>(self);
                const uint64_t value831 = *reinterpret_cast<const uint64_t*>(value751);
                reinterpret_cast<DispatchInterface_56*>(value751)->Invoke(0x200);
            }
        }
    }
}

// @f4 0x140219ae0  shared/misc/Workshop.cpp:13372
namespace ns_Workshop_lambda_f78f5459_operator_call {
struct Holder
{
    void* first;
    float* second;
};

void Workshop_PrepareToMoveStackedItem(void* object, void* source, float value);

int Workshop_lambda_f78f5459_operator_call(Holder* object, void* arChild)
{
    float* value = object->second;
    Workshop_PrepareToMoveStackedItem(arChild, object->first, *value);
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_f78f5459_operator_call

// @f4 0x140219b10  shared/misc/Workshop.cpp:13393
namespace ns_Workshop_lambda_df449300_operator_call {
// An axis-aligned box.
struct Box
{
    __m128 min;
    __m128 max;
};

extern Box Workshop_EditItemAABB; // the accumulated bounds

void bhkNPCollisionObject_GetAabb(void* object, Box* box);

struct Visitor
{
    int Workshop_lambda_df449300_operator_call(void* object);
};

// Grows the global bounds by the object's box.
int Visitor::Workshop_lambda_df449300_operator_call(void* apColObj)
{
    Box bodyAabb;
    bhkNPCollisionObject_GetAabb(apColObj, &bodyAabb);
    Workshop_EditItemAABB.min = _mm_min_ps(Workshop_EditItemAABB.min, bodyAabb.min);
    Workshop_EditItemAABB.max = _mm_max_ps(Workshop_EditItemAABB.max, bodyAabb.max);
    return BSVisit::Continue;
}
}   // namespace ns_Workshop_lambda_df449300_operator_call

// @f4 0x140219b60  shared/misc/Workshop.cpp:13398
// The global lower and upper bounds.  src: reasoned name
extern "C" __m128 Workshop_EditItemAABB;
extern "C" __m128 Workshop_EditItemAABB_m_max_m_quad_m128_f32_0;

// The callee that fills the bounds record.  src: traced callee
extern "C" bool bhkNPCollisionObject_GetAabb(void* self, void* pOut);

// Expands the global bounds with the object's bounds.  src: reasoned name
uint32_t Workshop_lambda_df449300_helper_func_cdecl(void* self)
{
    __m128 local[2];
    bhkNPCollisionObject_GetAabb(self, local);

    __m128 lo = Workshop_EditItemAABB;
    __m128 hi = Workshop_EditItemAABB_m_max_m_quad_m128_f32_0;
    lo = _mm_min_ps(lo, local[0]);
    hi = _mm_max_ps(hi, local[1]);
    Workshop_EditItemAABB = lo;
    Workshop_EditItemAABB_m_max_m_quad_m128_f32_0 = hi;
    return 0;
}

// @f4 0x140219bc0  shared/misc/Workshop.cpp:13472
namespace ns_Workshop_lambda_fa8d5452_operator_call {
struct EventSource;
struct EventTarget
{
    const void* dispatch;
    EventSource* source;
    uint32_t flags;

    bool NeedsReset() const { return (flags >> 11) & 1; }
};

void TESObjectREFR_Enable(EventTarget* target, bool enabled);

uint32_t Workshop_lambda_fa8d5452_operator_call(void*, EventTarget* arChild)
{
    if (arChild->NeedsReset())
        TESObjectREFR_Enable(arChild, false);
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_fa8d5452_operator_call

// @f4 0x140219bf0  shared/misc/Workshop.cpp:13476
namespace ns_Workshop_lambda_fa8d5452_helper_func_cdecl {
uint64_t TESObjectREFR_Enable(uint64_t, uint32_t);

uint32_t Workshop_lambda_fa8d5452_helper_func_cdecl(uint64_t arChild)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arChild + 0x10);
    if ((static_cast<uint8_t>((value1 >> 11)) & 1) == 0) {
        return BSContainer::Continue;
    }
    TESObjectREFR_Enable(arChild, 0);
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_fa8d5452_helper_func_cdecl

// @f4 0x140219c40  shared/misc/Workshop.cpp:13486
uint64_t BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(uint64_t);

uint32_t Workshop_lambda_81d1e7e1_operator_call(uint64_t self, uint64_t arChild)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arChild + 0x10);
    if ((static_cast<uint8_t>((value1 >> 11)) & 1) == 0) {
        return 1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t callResult1 = BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(value2);
    if (callResult1 == 0) {
        return 1;
    }
    *reinterpret_cast<uint64_t*>(callResult1) = arChild;
    return 1;
}

// @f4 0x140219c80  shared/misc/Workshop.cpp:13596
namespace ns_Workshop_lambda_77b646b0_operator_call {
struct Workshop_lambda_77b646b0_operator_call_Ref
{
    bool IsFlagged() const { return flag ? true : false; }
    uint8_t  unk00[0x10];
    uint32_t unkLow : 11;
    uint32_t flag   : 1;
    uint32_t unkHigh : 20;
};

void TESObjectREFR_Enable(Workshop_lambda_77b646b0_operator_call_Ref* ref, void* arg);

// Reasoned: functor; processes flagged references (bit 11 at 0x10); continues.
struct Workshop_lambda_77b646b0_operator_call_Functor
{
    int32_t Workshop_lambda_77b646b0_operator_call(Workshop_lambda_77b646b0_operator_call_Ref* ref);
};

int32_t Workshop_lambda_77b646b0_operator_call_Functor::Workshop_lambda_77b646b0_operator_call(Workshop_lambda_77b646b0_operator_call_Ref* arChild)
{
    if (arChild->IsFlagged())
        TESObjectREFR_Enable(arChild, NULL);
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_77b646b0_operator_call

// @f4 0x140219cb0  shared/misc/Workshop.cpp:13600
namespace ns_Workshop_lambda_77b646b0_helper_func_cdecl {
uint64_t TESObjectREFR_Enable(uint64_t, uint32_t);

uint32_t Workshop_lambda_77b646b0_helper_func_cdecl(uint64_t arChild)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arChild + 0x10);
    if ((static_cast<uint8_t>((value1 >> 11)) & 1) == 0) {
        return BSContainer::Continue;
    }
    TESObjectREFR_Enable(arChild, 0);
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_77b646b0_helper_func_cdecl

// @f4 0x140219cf0  shared/misc/Workshop.cpp:13638
extern unsigned char Workshop_ExpandActiveEditRequested;

void Workshop_ExpandActiveEdit()
{
    Workshop_ExpandActiveEditRequested = 1;
}

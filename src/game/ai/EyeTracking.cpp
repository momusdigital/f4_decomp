// Functions of game/ai/EyeTracking in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiMatrix3.h"
#include "NiPoint2.h"
#include "Setting.h"
#include <intrin.h>
#include <string.h>
#include "BSSpinLock.h"
#include <emmintrin.h>
#include <cstdint>
#include "BSTArray.h"
#include "shared/RefCounted.h"
#include "NiPoint3.h"
#include "NiTransform.h"
#include "NiObjectNET.h"
#include "NiPointer.h"
#include "NiAVObject.h"
#include "types/NiNode.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"
#include "types/BSGeometry.h"

// @f4 0x1409be340  game/ai/EyeTracking.cpp:194
namespace ns_GetEyeWorldSpaceTransforms {




class NiBound
{
public:
    NiPoint3 kCenter;   // name is a guess
    float fRadius;     // name is a guess
};


class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
};


class BSGeometry : public NiAVObject
{
};


namespace
{
// src: PC_PDB_2019 0x1409be340
void GetEyeWorldSpaceTransforms(const NiPointer<BSGeometry>* apNodes, const NiPointer<NiNode>* pEyeRotationParents,
                                unsigned int uiNumNodes, NiPoint3* apEyeWorldTranslations,
                                const NiMatrix3** apEyeParentWorldMatrices)
{
    for (unsigned int i = 0; i < uiNumNodes; ++i)
    {
        apEyeWorldTranslations[i] = apNodes[i]->m_kWorldBound.kCenter;
        apEyeParentWorldMatrices[i] = &pEyeRotationParents[i]->m_kWorld.m_Rotate;
    }
}
}
}   // namespace ns_GetEyeWorldSpaceTransforms

// @f4 0x1409be800  game/ai/EyeTracking.cpp:243
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CalculateTargetTexCoordOffsets {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

extern float fSinEyeLeftRightMaximumAngle, fSinEyeUpMaximumAngle, fSinEyeDownMaximumAngle;

extern SettingT<GameSettingCollection> fEyeProjectionMult;
namespace {
// src: PC_PDB_2019 0x1409be800
void CalculateTargetTexCoordOffsets(const NiPoint3 *apNormalizedRelativeToEye,
                                    const NiMatrix3 **apEyeParentWorldMatrices,
                                    unsigned uiNumToCompute,
                                    NiPoint2 *apTexCoords) {
  const unsigned count = uiNumToCompute;
  for (unsigned i = 0; i < count; ++i) {
    const NiMatrix3 &parent = *apEyeParentWorldMatrices[i];
    const NiPoint3 up = NiPoint3(parent.m_pEntry[2].v.x, parent.m_pEntry[2].v.y, parent.m_pEntry[2].v.z);
    const float upDot = (apNormalizedRelativeToEye[i] * up);
    const NiPoint3 upOffset = apNormalizedRelativeToEye[i] - upDot * up;
    float horizontal = -upOffset.z;
    const NiPoint3 right = NiPoint3(parent.m_pEntry[0].v.x, parent.m_pEntry[0].v.y, parent.m_pEntry[0].v.z);
    float vertical = (apNormalizedRelativeToEye[i] - right * (apNormalizedRelativeToEye[i] * right)).x;
    if (horizontal >= fSinEyeLeftRightMaximumAngle) horizontal = fSinEyeLeftRightMaximumAngle;
    const float horizontalScale = fEyeProjectionMult.Float();
    apTexCoords[i].x = (-fSinEyeLeftRightMaximumAngle > horizontal ? -fSinEyeLeftRightMaximumAngle : horizontal) * horizontalScale;
    if (vertical >= fSinEyeUpMaximumAngle) vertical = fSinEyeUpMaximumAngle;
    const float verticalScale = fEyeProjectionMult.Float();
    apTexCoords[i].y = (fSinEyeDownMaximumAngle > vertical ? fSinEyeDownMaximumAngle : vertical) * verticalScale;
  }
}
}
}   // namespace ns_CalculateTargetTexCoordOffsets
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1409beeb0  game/ai/EyeTracking.cpp:293
// PickRandomFromArray: 38 bytes.
// src: disasm analysis - array lookup with bitmask
extern "C" uint32_t BSRandom_UnsignedInt(void*);

struct SomeClass {
    float array[16];  // at offset 0
};

float PickRandomFromArray(SomeClass* this_, uint32_t mask)
{
    uint32_t ebx = mask;
    uint32_t eax = BSRandom_UnsignedInt(this_);
    eax &= ebx;
    return this_->array[eax];
}

// @f4 0x1409bf5f0  game/ai/EyeTracking.cpp:512
namespace ns_SwapEyeTrackingEntry {


class BSFaceGenAnimationData : public NiRefObject {};



template <class T>
void BSSwap(T& to, T& from)
{
    T saved = from;
    from = to;
    to = saved;
}


extern unsigned int HandleMap[];
extern float TimeToNextStateTransition[];
extern unsigned short EyeTrackingState[];
extern float TimeAtExtents[];
extern NiPointer<NiAVObject> HeadTrackTargets[];
extern NiPointer<BSGeometry> EyesTracking[];
extern NiPointer<NiNode> EyeRotationParents[];
extern NiPoint2 SaccadeTargets[];
extern NiPoint3 WorldSaccadeTargets[];
extern NiPointer<BSFaceGenAnimationData> FaceAnimationDatas[];
extern NiPointer<NiAVObject> spEyeTrackingDebugSphere[];

namespace
{
// src: PC_PDB_2019 0x1409bf5f0
void SwapEyeTrackingEntry(unsigned int auiFrom, unsigned int auiTo)
{
    if (auiFrom == auiTo)
        return;

    BSSwap(HandleMap[auiTo], HandleMap[auiFrom]);
    BSSwap(EyesTracking[auiTo], EyesTracking[auiFrom]);
    BSSwap(EyeRotationParents[auiTo], EyeRotationParents[auiFrom]);
    BSSwap(HeadTrackTargets[auiTo], HeadTrackTargets[auiFrom]);
    BSSwap(EyeTrackingState[auiTo], EyeTrackingState[auiFrom]);
    BSSwap(TimeToNextStateTransition[auiTo], TimeToNextStateTransition[auiFrom]);
    BSSwap(SaccadeTargets[auiTo], SaccadeTargets[auiFrom]);
    BSSwap(WorldSaccadeTargets[auiTo], WorldSaccadeTargets[auiFrom]);
    BSSwap(TimeAtExtents[auiTo], TimeAtExtents[auiFrom]);
    BSSwap(FaceAnimationDatas[auiTo], FaceAnimationDatas[auiFrom]);
    BSSwap(spEyeTrackingDebugSphere[auiTo], spEyeTrackingDebugSphere[auiFrom]);
}
}
}   // namespace ns_SwapEyeTrackingEntry

// @f4 0x1409bf7d0  game/ai/EyeTracking.cpp:543
namespace ns_ZeroEyeTrackingEntry {
// Clears one eye-tracking record: releases its five owned objects, resets its
// three counters and restores its look direction to the shared default.

extern unsigned char lambda_1472f570_operator_call_helper[];
extern unsigned char NiPoint3_ZERO[];
extern float NiPoint3_ZERO_z;

// Private stand-ins until the shared headers declare these types.
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    uint32_t refCount;
};

struct Point3
{
    Point3(const Point3& other) : x(other.x), y(other.y), z(other.z) {}
    Point3& operator=(const Point3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
    float x, y, z;
};

// src: PC_PDB_2019 0x1409bf7d0
void ZeroEyeTrackingEntry(unsigned int auiIndex)
{
    NiRefObject** owned0 = reinterpret_cast<NiRefObject**>(lambda_1472f570_operator_call_helper + 0x5a5d660);
    uint32_t* counter0 = reinterpret_cast<uint32_t*>(lambda_1472f570_operator_call_helper + 0x5a5d3b0);
    NiRefObject** owned1 = reinterpret_cast<NiRefObject**>(lambda_1472f570_operator_call_helper + 0x5a5d750);
    NiRefObject** owned2 = reinterpret_cast<NiRefObject**>(lambda_1472f570_operator_call_helper + 0x5a5d570);
    NiRefObject** owned3 = reinterpret_cast<NiRefObject**>(lambda_1472f570_operator_call_helper + 0x5a5daa0);
    uint32_t* counter1 = reinterpret_cast<uint32_t*>(lambda_1472f570_operator_call_helper + 0x5a5d430);
    uint32_t* counter2 = reinterpret_cast<uint32_t*>(lambda_1472f570_operator_call_helper + 0x5a5d4f0);
    NiRefObject** owned4 = reinterpret_cast<NiRefObject**>(lambda_1472f570_operator_call_helper + 0x5a5db90);
    Point3* direction = reinterpret_cast<Point3*>(lambda_1472f570_operator_call_helper + 0x5a5d930);

    NiRefObject* previous = owned0[auiIndex];
    counter0[auiIndex] = 0xFFFFFFFFu;
    if (previous)
    {
        owned0[auiIndex] = nullptr;
        uint32_t newRefCount = (uint32_t)_InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount));
        if (newRefCount == 0)
            previous->DeleteThis();
    }

    previous = owned1[auiIndex];
    if (previous)
    {
        owned1[auiIndex] = nullptr;
        uint32_t newRefCount = (uint32_t)_InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount));
        if (newRefCount == 0)
            previous->DeleteThis();
    }

    previous = owned2[auiIndex];
    if (previous)
    {
        owned2[auiIndex] = nullptr;
        uint32_t newRefCount = (uint32_t)_InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount));
        if (newRefCount == 0)
            previous->DeleteThis();
    }

    previous = owned3[auiIndex];
    counter1[auiIndex] = 0u;
    counter2[auiIndex] = 0u;
    if (previous)
    {
        owned3[auiIndex] = nullptr;
        uint32_t newRefCount = (uint32_t)_InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount));
        if (newRefCount == 0)
            previous->DeleteThis();
    }

    previous = owned4[auiIndex];
    if (previous)
    {
        owned4[auiIndex] = nullptr;
        uint32_t newRefCount = (uint32_t)_InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount));
        if (newRefCount == 0)
            previous->DeleteThis();
    }

    Point3 look = *reinterpret_cast<const Point3*>(NiPoint3_ZERO);
    Point3* target = &direction[auiIndex];
    target->x = look.x;
    float lookZ = NiPoint3_ZERO_z;
    target->y = look.y;
    target->z = lookZ;
}
}   // namespace ns_ZeroEyeTrackingEntry

// @f4 0x1409bf900  game/ai/EyeTracking.cpp:566
namespace ns_UpdateFaceAnimationDatas {
extern void* FaceAnimationDatas[];

void BSFaceGenAnimationData_SetLidsToFollowEyes(void* obj, float value);

// Applies each value in the input array to the corresponding object in the
// global table, skipping table slots that are empty.
void UpdateFaceAnimationDatas(float* apYCoordsA, uint32_t auiCount)
{
    void** table = FaceAnimationDatas;
    for (uint32_t i = 0; i < auiCount; ++i) {
        void* obj = table[i];
        if (obj)
            BSFaceGenAnimationData_SetLidsToFollowEyes(obj, apYCoordsA[i]);
    }
}
}   // namespace ns_UpdateFaceAnimationDatas

// @f4 0x1409bf960  game/ai/EyeTracking.cpp:583
namespace ns_EyeTrackingService_InitSDM {
extern int uiCurrentNumberTracking;
extern int uiNumNonNullTargets;
extern char HandleMap[0x78];
extern float TimeToNextStateTransition[0x1e];

extern SettingT<GameSettingCollection> fEyeUpMaximumAngleDegrees;
extern SettingT<GameSettingCollection> fEyeDownMaximumAngleDegrees;
extern SettingT<GameSettingCollection> fEyeLeftRightMaximumAngleDegrees;
extern SettingT<GameSettingCollection> fEyeMinTimeOnTargetBeforeSaccade;
extern SettingT<GameSettingCollection> fEyeMaxTimeOnTargetBeforeSaccade;
extern SettingT<GameSettingCollection> fEyeMinTimeOnSaccadeBeforeTransition;
extern SettingT<GameSettingCollection> fEyeMaxTimeOnSaccadeBeforeTransition;
extern SettingT<GameSettingCollection> fEyeLeftRightMaximumSaccadeCoordOffset;
extern SettingT<GameSettingCollection> fEyeUpMaximumSaccadeCoordOffset;
extern SettingT<GameSettingCollection> fEyeDownMaximumSaccadeCoordOffset;

extern char UpdateEyeUpMaximumAngleConstants;
extern char UpdateEyeDownMaximumAngleConstants;
extern char UpdateEyeLeftRightMaximumAngleConstants;
extern char UpdateMinTimeOnTargetBeforeSaccade;
extern char UpdateMaxTimeOnTargetBeforeSaccade;
extern char UpdateMinTimeOnSaccadeBeforeTransition;
extern char UpdateMaxTimeOnSaccadeBeforeTransition;
extern char UpdateLeftRightEyeSaccadePositions;
extern char UpdateUpDownEyeSaccadePositions;

extern void SettingHandlerMap_InstallSettingHandler(Setting*, void*);

void LocalFn() {
    if (uiCurrentNumberTracking == 0) {
        memset(HandleMap, 0xff, 0x78);
        uiCurrentNumberTracking = 0;
        uiNumNonNullTargets = 0;
        for (int i = 0; i < 0x1e; ++i) {
            TimeToNextStateTransition[i] = -1.0f;
        }
        SettingHandlerMap_InstallSettingHandler(&fEyeUpMaximumAngleDegrees, &UpdateEyeUpMaximumAngleConstants);
        SettingHandlerMap_InstallSettingHandler(&fEyeDownMaximumAngleDegrees, &UpdateEyeDownMaximumAngleConstants);
        SettingHandlerMap_InstallSettingHandler(&fEyeLeftRightMaximumAngleDegrees, &UpdateEyeLeftRightMaximumAngleConstants);
        SettingHandlerMap_InstallSettingHandler(&fEyeMinTimeOnTargetBeforeSaccade, &UpdateMinTimeOnTargetBeforeSaccade);
        SettingHandlerMap_InstallSettingHandler(&fEyeMaxTimeOnTargetBeforeSaccade, &UpdateMaxTimeOnTargetBeforeSaccade);
        SettingHandlerMap_InstallSettingHandler(&fEyeMinTimeOnSaccadeBeforeTransition, &UpdateMinTimeOnSaccadeBeforeTransition);
        SettingHandlerMap_InstallSettingHandler(&fEyeMaxTimeOnSaccadeBeforeTransition, &UpdateMaxTimeOnSaccadeBeforeTransition);
        SettingHandlerMap_InstallSettingHandler(&fEyeLeftRightMaximumSaccadeCoordOffset, &UpdateLeftRightEyeSaccadePositions);
        SettingHandlerMap_InstallSettingHandler(&fEyeUpMaximumSaccadeCoordOffset, &UpdateUpDownEyeSaccadePositions);
        SettingHandlerMap_InstallSettingHandler(&fEyeDownMaximumSaccadeCoordOffset, &UpdateUpDownEyeSaccadePositions);
    }
}
}   // namespace ns_EyeTrackingService_InitSDM

// @f4 0x1409bfa90  game/ai/EyeTracking.cpp:607
namespace ns_EyeTrackingService_KillSDM {
struct NiRefObject
{
    virtual void unk00() = 0;
    virtual void DeleteThis() = 0;
    uint32_t m_uiRefCount;
};

struct GlobalData
{
    uint8_t unk0000[0x5a5d3b0];
    uint32_t state[0x20];
    uint32_t unk430[0x30];
    uint32_t unk4f0[0x20];
    NiRefObject* unk570[0x1e];
    NiRefObject* unk660[0x1e];
    NiRefObject* unk750[0x3c];
    struct Point3 {
        float x, y, z;
        Point3() {}
        Point3(const Point3& o) : x(o.x), y(o.y), z(o.z) {}
        Point3& operator=(const Point3& o) { x = o.x; y = o.y; z = o.z; return *this; }
    } unk930[0x1e];
    uint8_t unk968[8];
    NiRefObject* unkaa0[0x1e];
    NiRefObject* unkb90[0x1e];
};

extern GlobalData lambda_1472f570_operator_call_helper;
extern uint32_t uiCurrentNumberTracking;
extern uint32_t uiNumNonNullTargets;
extern GlobalData::Point3 NiPoint3_ZERO;

static inline void ReleaseRef(NiRefObject* object)
{
    uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&object->m_uiRefCount));
    if (newRefCount == 0)
        object->DeleteThis();
}

// src: PC_PDB_2019 0x1409bfa90
struct EyeTrackingService { static void KillSDM(); };

void EyeTrackingService::KillSDM()
{
    uintptr_t zero = 0;
    uint32_t i = static_cast<uint32_t>(zero);

    if (uiCurrentNumberTracking > static_cast<uint32_t>(zero))
    {
        do
        {
            uint32_t index = i;

            NiRefObject* old = (&lambda_1472f570_operator_call_helper)->unk660[index];
            (&lambda_1472f570_operator_call_helper)->state[index] = 0xffffffff;
            if (old)
            {
                (&lambda_1472f570_operator_call_helper)->unk660[index] = reinterpret_cast<NiRefObject*>(zero);
                ReleaseRef(old);
            }

            old = (&lambda_1472f570_operator_call_helper)->unk750[index];
            if (old)
            {
                (&lambda_1472f570_operator_call_helper)->unk750[index] = reinterpret_cast<NiRefObject*>(zero);
                ReleaseRef(old);
            }

            old = (&lambda_1472f570_operator_call_helper)->unk570[index];
            if (old)
            {
                (&lambda_1472f570_operator_call_helper)->unk570[index] = reinterpret_cast<NiRefObject*>(zero);
                ReleaseRef(old);
            }

            old = (&lambda_1472f570_operator_call_helper)->unkaa0[index];
            (&lambda_1472f570_operator_call_helper)->unk430[index] = static_cast<uint32_t>(zero);
            (&lambda_1472f570_operator_call_helper)->unk4f0[index] = static_cast<uint32_t>(zero);
            if (old)
            {
                (&lambda_1472f570_operator_call_helper)->unkaa0[index] = reinterpret_cast<NiRefObject*>(zero);
                ReleaseRef(old);
            }

            old = (&lambda_1472f570_operator_call_helper)->unkb90[index];
            if (old)
            {
                (&lambda_1472f570_operator_call_helper)->unkb90[index] = reinterpret_cast<NiRefObject*>(zero);
                ReleaseRef(old);
            }

            (&lambda_1472f570_operator_call_helper)->unk930[index] = NiPoint3_ZERO;

            ++i;
        } while (i < uiCurrentNumberTracking);
    }

    uiCurrentNumberTracking = static_cast<uint32_t>(zero);
    uiNumNonNullTargets = static_cast<uint32_t>(zero);
}
}   // namespace ns_EyeTrackingService_KillSDM

// @f4 0x1409bfbf0  game/ai/EyeTracking.cpp:620
namespace ns_EyeTrackingService_ChangePlayersEye {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiAVObject
{
public:
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

extern BSSpinLock EyeTrackingLock_2;
extern unsigned uiCurrentNumberTracking;
extern NiPointer<NiAVObject> HeadTrackTargets[];

namespace EyeTrackingService {
// src: PC_PDB_2019 0x1409bfbf0
void ChangePlayersEye(const NiPointer<NiAVObject>& aspFrom, const NiPointer<NiAVObject>& aspTo)
{
    EyeTrackingLock_2.Lock();
    if (aspFrom.m_pObject && aspTo.m_pObject) {
        for (unsigned i = 0; i < uiCurrentNumberTracking; i++) {
            NiAVObject* old = HeadTrackTargets[i].m_pObject;
            if (old == aspFrom.m_pObject && old != aspTo.m_pObject) {
                NiAVObject* n = aspTo.m_pObject;
                if (n) _InterlockedIncrement(&n->refCount);
                HeadTrackTargets[i].m_pObject = n;
                if (old && AtomicDecrement(&old->refCount) == 0) old->DeleteThis();
            }
        }
    }
    EyeTrackingLock_2.Unlock();
}
}
}   // namespace ns_EyeTrackingService_ChangePlayersEye

// @f4 0x1409bfcd0  game/ai/EyeTracking.cpp:635
namespace ns_EyeTrackingService_SetNewEyeGeometry {
extern "C" void BSSpinLock_Lock(void* self, uint32_t a);
extern "C" uint32_t uiCurrentNumberTracking;
extern "C" uint32_t HandleMap;
extern "C" uint8_t EyesTracking;
extern "C" volatile long EyeTrackingLock_2;
extern "C" volatile long EyeTrackingLock_uiLockCount;

extern "C" void EyeTrackingService_SetNewEyeGeometry(uint32_t auiHandle, void** aspGeometry)
{
    BSSpinLock_Lock(const_cast<long*>(&EyeTrackingLock_2), 0);
    uint32_t count = uiCurrentNumberTracking;
    uint32_t idx = 0;
    if (count != 0) {
        uint32_t* table = &HandleMap;
        do {
            if (*table == auiHandle) {
                uint8_t* base = &EyesTracking;
                void** slot = reinterpret_cast<void**>(base + static_cast<uint64_t>(idx) * 8);
                void* newPtr = *aspGeometry;
                void* oldPtr = *slot;
                if (oldPtr != newPtr) {
                    if (newPtr != nullptr) {
                        _InterlockedIncrement(&reinterpret_cast<RefCounted*>(newPtr)->refCount);
                    }
                    *slot = newPtr;
                    if (oldPtr != nullptr) {
                        if (_InterlockedDecrement(&reinterpret_cast<RefCounted*>(oldPtr)->refCount) == 0) {
                            void** vtbl = *reinterpret_cast<void***>(oldPtr);
                            reinterpret_cast<void(*)(void*)>(vtbl[1])(oldPtr);
                        }
                    }
                }
                break;
            }
            ++idx;
            ++table;
        } while (idx < count);
    }
    long cur = EyeTrackingLock_uiLockCount;
    if (cur - 1 == 0) {
        EyeTrackingLock_2 = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&EyeTrackingLock_uiLockCount, 0, cur);
    } else {
        _InterlockedDecrement(&EyeTrackingLock_uiLockCount);
    }
}
}   // namespace ns_EyeTrackingService_SetNewEyeGeometry

// @f4 0x1409bfdb0  game/ai/EyeTracking.cpp:653
namespace ns_EyeTrackingService_AddEyeTarget {
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long m_uiRefCount;
  long release() {
    long left = _InterlockedDecrement(&m_uiRefCount);
    if (!left)
      DeleteThis();
    return left;
  }
};
struct EyeNodePtr {
  NiRefObject *node;
  EyeNodePtr &operator=(const EyeNodePtr &source) {
    NiRefObject *incoming = source.node;
    NiRefObject *previous = node;
    if (previous != incoming) {
      if (incoming)
        _InterlockedIncrement(&incoming->m_uiRefCount);
      node = incoming;
      if (previous)
        previous->release();
    }
    return *this;
  }
};

struct EyePoint {
  float x, y, z;
  EyePoint &operator=(const EyePoint &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
extern const EyePoint NiPoint3_ZERO;
extern EyePoint WorldSaccadeTargets[30];
extern EyeNodePtr EyesTracking[30], EyeRotationParents[30], HeadTrackTargets[30],
    FaceAnimationDatas[30];
extern unsigned uiCurrentNumberTracking, uiNumNonNullTargets, uiNextValidHandle;
extern unsigned HandleMap[30], TimeAtExtents[30];
extern unsigned short EyeTrackingState[30];
extern float TimeToNextStateTransition[30];
extern BSSpinLock EyeTrackingLock_2;
extern void BSSpinLock_Lock(BSSpinLock *, unsigned);
extern void SwapEyeTrackingEntry_uint(unsigned, unsigned);
struct EyeTrackingLock {
  BSSpinLock &lock;
  EyeTrackingLock(BSSpinLock &mutex) : lock(mutex) { BSSpinLock_Lock(&lock, 0); }
  void release() {
    long previous = lock.lockCount;
    long *count = (long*)&lock.lockCount;
    if (previous - 1 == 0) {
      lock.owningThread = 0;
      _mm_mfence();
      _InterlockedCompareExchange(count, 0, previous);
    } else
      _InterlockedDecrement(count);
  }
};
unsigned EyeTrackingService_AddEyeTarget(const EyeNodePtr &aspGeometry, const EyeNodePtr &aspRotationObject,
                       const EyeNodePtr &aspTarget, const EyeNodePtr &aspFace) {
  EyeTrackingLock guard(EyeTrackingLock_2);
  unsigned id = ~0u;
  if (aspGeometry.node && aspRotationObject.node && uiCurrentNumberTracking < 30) {
    EyesTracking[uiCurrentNumberTracking] = aspGeometry;
    EyeRotationParents[uiCurrentNumberTracking] = aspRotationObject;
    HeadTrackTargets[uiCurrentNumberTracking] = aspTarget;
    id = uiNextValidHandle++;
    HandleMap[uiCurrentNumberTracking] = id;
    TimeToNextStateTransition[uiCurrentNumberTracking] = -1.0f;
    TimeAtExtents[uiCurrentNumberTracking] = 0;
    EyeTrackingState[uiCurrentNumberTracking] = 16;
    FaceAnimationDatas[uiCurrentNumberTracking] = aspFace;
    WorldSaccadeTargets[uiCurrentNumberTracking] = NiPoint3_ZERO;
    if (aspTarget.node) {
      if (uiNumNonNullTargets != uiCurrentNumberTracking)
        SwapEyeTrackingEntry_uint(uiNumNonNullTargets, uiCurrentNumberTracking);
      ++uiNumNonNullTargets;
    }
    ++uiCurrentNumberTracking;
  }
  guard.release();
  return id;
}
}   // namespace ns_EyeTrackingService_AddEyeTarget

// @f4 0x1409bfff0  game/ai/EyeTracking.cpp:692
namespace ns_EyeTrackingService_ChangeEyeTarget {
// src: PC_PDB_2019 0x1409bfff0

struct NiAVObject {
    virtual void V0();
    virtual void DeleteThis();
    uint32_t refCount;
};

struct NiPointerAV {
    NiAVObject* ptr;

    NiPointerAV& operator=(NiAVObject* rhs) {
        if (ptr != rhs) {
            NiAVObject* old = ptr;
            if (rhs) {
                _InterlockedIncrement(reinterpret_cast<long*>(&rhs->refCount));
            }
            ptr = rhs;
            if (old && _InterlockedDecrement(reinterpret_cast<long*>(&old->refCount)) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }
};

struct Vec3 {
    float x;
    float y;
    float z;

    Vec3& operator=(const Vec3& o) {
        float vx = o.x;
        float vy = o.y;
        float vz = o.z;
        x = vx;
        y = vy;
        z = vz;
        return *this;
    }
};

extern "C" {
extern BSSpinLock EyeTrackingLock_2;
extern uint32_t uiCurrentNumberTracking;
extern uint32_t uiNumNonNullTargets;
extern uint32_t HandleMap[];
extern float TimeToNextStateTransition[];
extern uint16_t EyeTrackingState[];
extern NiPointerAV HeadTrackTargets[];
extern Vec3 WorldSaccadeTargets[];
extern NiPointerAV spEyeTrackingDebugSphere[];
extern Vec3 NiPoint3_ZERO;

void SwapEyeTrackingEntry_uint(uint32_t, uint32_t);
}

namespace EyeTrackingService {
void ChangeEyeTarget(uint32_t auiHandle, const NiPointerAV& aspTarget) {
    EyeTrackingLock_2.Lock();
    for (uint32_t i = 0; i < uiCurrentNumberTracking; ++i) {
        if (HandleMap[i] == auiHandle) {
            NiAVObject* cur = HeadTrackTargets[i].ptr;
            EyeTrackingState[i] = 16;
            TimeToNextStateTransition[i] = -1.0f;
            NiAVObject* target = aspTarget.ptr;
            if (target) {
                if (cur) {
                    HeadTrackTargets[i] = target;
                } else {
                    _InterlockedIncrement(reinterpret_cast<long*>(&target->refCount));
                    HeadTrackTargets[i].ptr = target;
                    SwapEyeTrackingEntry_uint(i, uiNumNonNullTargets);
                    uiNumNonNullTargets++;
                }
            } else if (cur) {
                HeadTrackTargets[i].ptr = nullptr;
                long count79 = _InterlockedDecrement(reinterpret_cast<long*>(&cur->refCount));
                if (count79 == 0) {
                    cur->DeleteThis();
                }
                NiAVObject* other = spEyeTrackingDebugSphere[i].ptr;
                if (other) {
                    spEyeTrackingDebugSphere[i].ptr = nullptr;
                    if (_InterlockedDecrement(reinterpret_cast<long*>(&other->refCount)) == 0) {
                        other->DeleteThis();
                    }
                }
                WorldSaccadeTargets[i] = NiPoint3_ZERO;
                SwapEyeTrackingEntry_uint(i, uiNumNonNullTargets - 1);
                uiNumNonNullTargets--;
            }
            i = uiCurrentNumberTracking;
        }
    }
    EyeTrackingLock_2.Unlock();
}
}
}   // namespace ns_EyeTrackingService_ChangeEyeTarget

// @f4 0x1409c01e0  game/ai/EyeTracking.cpp:735
namespace ns_EyeTrackingService_RemoveEyeTarget {
struct Block64 {
    uint64_t q0, q1, q2, q3, q4, q5, q6, q7;
};
struct Block128 {
    Block64 b0, b1;
};

struct Vec2 {
    float x, y;
};

struct ArrHeader {
    uint32_t f0, f4, f8;
    Vec2 items[1];
};

struct Sub {
    Block64 f00;
    uint64_t f40, f48, f50;
    ArrHeader* m58;
};

struct Obj {
    Block128 f000, f080;
    uint64_t f100, f108, f110, f118, f120, f128, f130;
    Sub* m138;
};

extern uint32_t uiCurrentNumberTracking;
extern uint32_t uiNumNonNullTargets;
extern uint32_t HandleMap[30];
extern BSSpinLock EyeTrackingLock_2;
extern void* HeadTrackTargets[30];
extern Obj* EyesTracking[30];
extern uint32_t BSShaderManager_St_uiTextureTransformCurrentBuffer;
extern "C" void SwapEyeTrackingEntry_uint(uint32_t a, uint32_t b);
extern "C" void ZeroEyeTrackingEntry(uint32_t a);

void cand(uint32_t* arg1, Vec2* apCurrentUV) {
    EyeTrackingLock_2.Lock();
    for (uint32_t i = 0; i < uiCurrentNumberTracking; ++i) {
        if (HandleMap[i] == *arg1) {
            if (apCurrentUV) {
                Sub* sub = EyesTracking[i]->m138;
                if (sub) {
                    Vec2 v = sub->m58->items[BSShaderManager_St_uiTextureTransformCurrentBuffer];
                    apCurrentUV->x = v.x;
                    apCurrentUV->y = v.y;
                }
            }
            if (HeadTrackTargets[i] == nullptr) {
                SwapEyeTrackingEntry_uint(i, uiCurrentNumberTracking - 1);
            } else {
                SwapEyeTrackingEntry_uint(i, uiNumNonNullTargets - 1);
                if (uiNumNonNullTargets != uiCurrentNumberTracking) {
                    SwapEyeTrackingEntry_uint(uiNumNonNullTargets - 1, uiCurrentNumberTracking - 1);
                }
                --uiNumNonNullTargets;
            }
            ZeroEyeTrackingEntry(uiCurrentNumberTracking - 1);
            --uiCurrentNumberTracking;
            i = uiCurrentNumberTracking;
        }
    }
    *arg1 = 0xffffffffu;
    EyeTrackingLock_2.Unlock();
}
}   // namespace ns_EyeTrackingService_RemoveEyeTarget

// @f4 0x1409c0360  game/ai/EyeTracking.cpp:781
extern BSSpinLock EyeTrackingLock_2;
extern uint32_t uiCurrentNumberTracking;
extern uint32_t HandleMap[];
extern float TimeToNextStateTransition[];
extern uint16_t EyeTrackingState[];

void EyeTrackingService_TrackTargetFor(uint32_t key, float val) {
    EyeTrackingLock_2.Lock();
    uint32_t n = uiCurrentNumberTracking;
    for (uint32_t i = 0; i < n; ++i) {
        if (HandleMap[i] == key) {
            TimeToNextStateTransition[i] = val;
            EyeTrackingState[i] = 16;
            i = n;
        }
    }
    EyeTrackingLock_2.Unlock();
}

// @f4 0x1409c0af0  game/ai/EyeTracking.cpp:863
namespace ns_EyeTrackingService_ReleaseAtExtents {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Locks a spin lock for the scope.  src: modding community (BSAutoLock)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock* lock) : lock(lock) {
        if (lock) {
            BSSpinLock_Lock(lock, 0);
        }
    }
    ~BSAutoLock() {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

extern BSSpinLock EyeTrackingLock_2;
extern uint32_t uiCurrentNumberTracking;
extern uint32_t HandleMap[];
extern uint16_t EyeTrackingState[];

// Marks the registered entry for id with flag 0x100.
void EyeTrackingService_ReleaseAtExtents(uint32_t auiHandleC) {
    BSAutoLock guard(&EyeTrackingLock_2);
    uint32_t count = uiCurrentNumberTracking;
    for (uint32_t i = 0; i < count; ++i) {
        if (HandleMap[i] == auiHandleC) {
            EyeTrackingState[i] |= 0x100;
            i = count;
        }
    }
}
}   // namespace ns_EyeTrackingService_ReleaseAtExtents

// @f4 0x1409c0b80  game/ai/EyeTracking.cpp:874
namespace ns_EyeTrackingService_MaintainAtExtents {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t flag);
extern "C" uint32_t uiCurrentNumberTracking;
extern "C" volatile long EyeTrackingLock_2;
extern "C" volatile long EyeTrackingLock_uiLockCount;
extern "C" uint8_t lambda_1472f570_operator_call_helper;

extern "C" void EyeTrackingService_MaintainAtExtents(uint32_t auiHandleC)
{
    BSSpinLock_Lock(reinterpret_cast<BSSpinLock*>(const_cast<long*>(&EyeTrackingLock_2)), 0);
    uint32_t count = uiCurrentNumberTracking;
    uint32_t i = 0;
    if (count != 0) {
        uint8_t* base = &lambda_1472f570_operator_call_helper;
        do {
            if (*reinterpret_cast<uint32_t*>(base + 0x5a5d3b0 + static_cast<uint64_t>(i) * 4) == auiHandleC) {
                *reinterpret_cast<uint16_t*>(base + 0x5a5d4a8 + static_cast<uint64_t>(i) * 2) &= 0xfeff;
                i = count;
            }
            ++i;
        } while (i < count);
    }
    long lockCount = EyeTrackingLock_uiLockCount;
    if (lockCount - 1 == 0) {
        EyeTrackingLock_2 = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&EyeTrackingLock_uiLockCount, 0, lockCount);
    } else {
        _InterlockedDecrement(&EyeTrackingLock_uiLockCount);
    }
}
}   // namespace ns_EyeTrackingService_MaintainAtExtents

// @f4 0x1409c0c30  bscore/BSCoreUtils.h:112
namespace ns_BSSwap_NiPointer_BSFaceGenAnimationData {
// src: reasoned (refcounted smart-pointer swap at 0x1409c0c30)
class BSFaceGenAnimationData {
public:
    virtual void Unknown0();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0) DeleteThis();
    }

    long m_uiRefCount;
};

class SmartPointer {
public:
    SmartPointer& operator=(const SmartPointer& rhs) {
        BSFaceGenAnimationData* old = object;
        BSFaceGenAnimationData* value = rhs.object;
        if (old != value) {
            if (value) value->IncRefCount();
            object = value;
            if (old) old->DecRefCount();
        }
        return *this;
    }
    SmartPointer& operator=(BSFaceGenAnimationData* rhs) {
        BSFaceGenAnimationData* old = object;
        BSFaceGenAnimationData* value = rhs;
        if (old != value) {
            if (value) value->IncRefCount();
            object = value;
            if (old) old->DecRefCount();
        }
        return *this;
    }

    BSFaceGenAnimationData* object;
};

class Holder {
public:
    SmartPointer pointer;
};

void BSSwap_NiPointer_BSFaceGenAnimationData(Holder* at1, SmartPointer* at2) {
    BSFaceGenAnimationData* temp = at2->object;
    if (temp) temp->IncRefCount();

    *at2 = at1->pointer;
    at1->pointer = temp;

    if (temp) temp->DecRefCount();
}
}   // namespace ns_BSSwap_NiPointer_BSFaceGenAnimationData

// @f4 0x1409c0cc0  bscore/BSCoreUtils.h:112
namespace ns_BSSwap_NiPointer_BSGeometry {

class SmartPointer {
public:
    SmartPointer& operator=(const SmartPointer& rhs) {
        BSGeometry* old = object;
        BSGeometry* value = rhs.object;
        if (old != value) {
            if (value) value->IncRefCount();
            object = value;
            if (old) old->DecRefCount();
        }
        return *this;
    }
    SmartPointer& operator=(BSGeometry* rhs) {
        BSGeometry* old = object;
        BSGeometry* value = rhs;
        if (old != value) {
            if (value) value->IncRefCount();
            object = value;
            if (old) old->DecRefCount();
        }
        return *this;
    }

    BSGeometry* object;
};

class Holder {
public:
    SmartPointer pointer;
};

void BSSwap_NiPointer_BSGeometry(Holder* at1, SmartPointer* at2) {
    BSGeometry* temp = at2->object;
    if (temp) temp->IncRefCount();

    *at2 = at1->pointer;
    at1->pointer = temp;

    if (temp) temp->DecRefCount();
}
}   // namespace ns_BSSwap_NiPointer_BSGeometry

// @f4 0x1409c0d50  bscore/BSCoreUtils.h:112
namespace ns_BSSwap_NiPointer_NiAVObject {

class SmartPointer {
public:
    SmartPointer& operator=(const SmartPointer& rhs) {
        NiAVObject* old = object;
        NiAVObject* value = rhs.object;
        if (old != value) {
            if (value) value->IncRefCount();
            object = value;
            if (old) old->DecRefCount();
        }
        return *this;
    }
    SmartPointer& operator=(NiAVObject* rhs) {
        NiAVObject* old = object;
        NiAVObject* value = rhs;
        if (old != value) {
            if (value) value->IncRefCount();
            object = value;
            if (old) old->DecRefCount();
        }
        return *this;
    }

    NiAVObject* object;
};

class Holder {
public:
    SmartPointer pointer;
};

void BSSwap_NiPointer_NiAVObject(Holder* at1, SmartPointer* at2) {
    NiAVObject* temp = at2->object;
    if (temp) temp->IncRefCount();

    *at2 = at1->pointer;
    at1->pointer = temp;

    if (temp) temp->DecRefCount();
}
}   // namespace ns_BSSwap_NiPointer_NiAVObject

// @f4 0x1409c0de0  bscore/BSCoreUtils.h:112
namespace ns_BSSwap_NiPointer_NiNode {

class SmartPointer {
public:
    SmartPointer& operator=(const SmartPointer& rhs) {
        NiNode* old = object;
        NiNode* value = rhs.object;
        if (old != value) {
            if (value) value->IncRefCount();
            object = value;
            if (old) old->DecRefCount();
        }
        return *this;
    }
    SmartPointer& operator=(NiNode* rhs) {
        NiNode* old = object;
        NiNode* value = rhs;
        if (old != value) {
            if (value) value->IncRefCount();
            object = value;
            if (old) old->DecRefCount();
        }
        return *this;
    }

    NiNode* object;
};

class Holder {
public:
    SmartPointer pointer;
};

void BSSwap_NiPointer_NiNode(Holder* at1, SmartPointer* at2) {
    NiNode* temp = at2->object;
    if (temp) temp->IncRefCount();

    *at2 = at1->pointer;
    at1->pointer = temp;

    if (temp) temp->DecRefCount();
}
}   // namespace ns_BSSwap_NiPointer_NiNode

// @f4 0x142a739d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_EyeTracking {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_EyeTracking;

void init_BSResource_StreamerTraits_MaxKeyValue_EyeTracking()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_EyeTracking);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_EyeTracking

// @f4 0x142a739e0  game/ai/EyeTracking.cpp:107
namespace ns_init_EyeRotationParents {
extern "C" void atexit_EyeRotationParents();
extern "C" int atexit_atonexit(void (__cdecl*)());

// The engine global zeroed by the initialiser.
// src: reasoned name
extern "C" uint64_t EyeRotationParents[];

// Zero-initialises the global and registers its destructor.
// src: reasoned name
void init_EyeRotationParents()
{
    uint64_t* slot = EyeRotationParents;
    for (uint32_t i = 0; i < 0x1e; ++i)
        slot[i] = 0;
    atexit_atonexit(atexit_EyeRotationParents);
}
}   // namespace ns_init_EyeRotationParents

// @f4 0x142a73a40  game/ai/EyeTracking.cpp:117
extern int EyeTrackingLock_uiLockCount;

void init_EyeTrackingLock()
{
    EyeTrackingLock_uiLockCount = 0;
}

// @f4 0x142a73a50  game/ai/EyeTracking.cpp:106
namespace ns_init_EyesTracking {
extern "C" void atexit_EyesTracking();
extern "C" int atexit_atonexit(void (__cdecl*)());

// The engine global zeroed by the initialiser.
// src: reasoned name
extern "C" uint64_t EyesTracking[];

// Zero-initialises the global and registers its destructor.
// src: reasoned name
void init_EyesTracking()
{
    uint64_t* slot = EyesTracking;
    for (uint32_t i = 0; i < 0x1e; ++i)
        slot[i] = 0;
    atexit_atonexit(atexit_EyesTracking);
}
}   // namespace ns_init_EyesTracking

// @f4 0x142a73ab0  game/ai/EyeTracking.cpp:114
namespace ns_init_FaceAnimationDatas {
extern void* FaceAnimationDatas[30];

void atexit_FaceAnimationDatas();          // dynamic atexit destructor for FaceAnimationDatas // src: PDB 1.10.155
__int64 atexit_atonexit(__int64); // atexit

// dynamic initializer for FaceAnimationDatas // src: PDB 1.10.155
__int64 init_FaceAnimationDatas()
{
    for (int i = 0; i < 30; ++i)
        FaceAnimationDatas[i] = nullptr;
    return atexit_atonexit((__int64)&atexit_FaceAnimationDatas);
}
}   // namespace ns_init_FaceAnimationDatas

// @f4 0x142a73b10  game/ai/EyeTracking.cpp:105
namespace ns_init_HeadTrackTargets {
extern "C" void atexit_HeadTrackTargets();
extern "C" int atexit_atonexit(void (__cdecl*)());

// The engine global zeroed by the initialiser.
// src: reasoned name
extern "C" uint64_t HeadTrackTargets[];

// Zero-initialises the global and registers its destructor.
// src: reasoned name
void init_HeadTrackTargets()
{
    uint64_t* slot = HeadTrackTargets;
    for (uint32_t i = 0; i < 0x1e; ++i)
        slot[i] = 0;
    atexit_atonexit(atexit_HeadTrackTargets);
}
}   // namespace ns_init_HeadTrackTargets

// @f4 0x142a73b70  game/ai/EyeTracking.cpp:115
extern "C" void atexit_spEyeTrackingDebugSphere();
extern "C" int atexit_atonexit(void (__cdecl*)());

// The engine global zeroed by the initialiser.
// src: reasoned name
extern "C" uint64_t spEyeTrackingDebugSphere[];

// Zero-initialises the global and registers its destructor.
// src: reasoned name
void init_spEyeTrackingDebugSphere()
{
    uint64_t* slot = spEyeTrackingDebugSphere;
    for (uint32_t i = 0; i < 0x1e; ++i)
        slot[i] = 0;
    atexit_atonexit(atexit_spEyeTrackingDebugSphere);
}

// @f4 0x142bc5fe0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_EyeTracking {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_EyeTracking()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_EyeTracking

// @f4 0x142bc5ff0
namespace ns_atexit_EyeRotationParents {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A static array of 30 reference-counted pointers; atexit_EyeRotationParents is its atexit destructor.
extern NiPointer<NiRefObject> EyeRotationParents[30];

void atexit_EyeRotationParents()
{
	NiPointer<NiRefObject>* element = EyeRotationParents + 30;
	for (int count = 29; count >= 0; --count) {
		--element;
		element->Release();
	}
}
}   // namespace ns_atexit_EyeRotationParents

// @f4 0x142bc6040
namespace ns_atexit_EyesTracking {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A static array of 30 reference-counted pointers; atexit_EyesTracking is its atexit destructor.
extern NiPointer<NiRefObject> EyesTracking[30];

void atexit_EyesTracking()
{
	NiPointer<NiRefObject>* element = EyesTracking + 30;
	for (int count = 29; count >= 0; --count) {
		--element;
		element->Release();
	}
}
}   // namespace ns_atexit_EyesTracking

// @f4 0x142bc6090
namespace ns_atexit_FaceAnimationDatas {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A static array of 30 reference-counted pointers; atexit_FaceAnimationDatas is its atexit destructor.
extern NiPointer<NiRefObject> FaceAnimationDatas[30];

void atexit_FaceAnimationDatas()
{
	NiPointer<NiRefObject>* element = FaceAnimationDatas + 30;
	for (int count = 29; count >= 0; --count) {
		--element;
		element->Release();
	}
}
}   // namespace ns_atexit_FaceAnimationDatas

// @f4 0x142bc60e0
namespace ns_atexit_HeadTrackTargets {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A static array of 30 reference-counted pointers; atexit_HeadTrackTargets is its atexit destructor.
extern NiPointer<NiRefObject> HeadTrackTargets[30];

void atexit_HeadTrackTargets()
{
	NiPointer<NiRefObject>* element = HeadTrackTargets + 30;
	for (int count = 29; count >= 0; --count) {
		--element;
		element->Release();
	}
}
}   // namespace ns_atexit_HeadTrackTargets

// @f4 0x142bc6130
namespace ns_atexit_spEyeTrackingDebugSphere {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A static array of 30 reference-counted pointers; atexit_spEyeTrackingDebugSphere is its atexit destructor.
extern NiPointer<NiRefObject> spEyeTrackingDebugSphere[30];

void atexit_spEyeTrackingDebugSphere()
{
	NiPointer<NiRefObject>* element = spEyeTrackingDebugSphere + 30;
	for (int count = 29; count >= 0; --count) {
		--element;
		element->Release();
	}
}
}   // namespace ns_atexit_spEyeTrackingDebugSphere

// Functions of game/ai/BGSProcedureCompanionUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MagicTarget.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "MemoryManager.h"
#include <xmmintrin.h>
#include <float.h>
#include <algorithm>
#include "IMovementState.h"

// @f4 0x140837680  game/ai/BGSProcedureCompanionUtils.cpp:185
namespace ns_CompanionWarpUtil_CheckDistancesWarpRequest {
struct BSTSmartPointerIntrusiveRefCount;

template <class T>
__forceinline T Max(T a, T b)
{
    return a > b ? a : b;
}

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pOld = pPtr;
        if (pOld) {
            if (_InterlockedDecrement(&pOld->iRefCount) == 0)
                delete pOld;
        }
    }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// Q14: the 16-byte infinity mask NiPoint3A::Length compares against has no name in the symbol map
extern const __m128 DirectX_g_XMInfinity;

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
    }
    NiPoint3A operator-(const NiPoint3A& arPoint) const
    {
        NiPoint3A kResult;
        _mm_store_ps(&kResult.x, _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&arPoint.x)));
        return kResult;
    }
    float Length() const
    {
        __m128 kSquared = _mm_load_ps(&x);
        kSquared = _mm_mul_ps(kSquared, kSquared);
        __m128 kOther = _mm_shuffle_ps(kSquared, kSquared, 0x66);
        kSquared = _mm_add_ss(kSquared, kOther);
        kOther = _mm_shuffle_ps(kOther, kOther, 0x55);
        kSquared = _mm_add_ss(kSquared, kOther);
        __m128 kLength = _mm_sqrt_ps(_mm_shuffle_ps(kSquared, kSquared, 0));
        kLength = _mm_and_ps(_mm_cmpneq_ps(kLength, DirectX_g_XMInfinity), kLength);
        return _mm_cvtss_f32(kLength);
    }

    float w;   // 0c
};

// BSPathingSolution (named Container in the shared symbol map)
class Container {
public:
    ~Container();
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    long iRefCount;                    // 00
    int unk04;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned int uiNumPoints;          // a0
};

class IMovementQueryPathFollowing {
public:
    virtual ~IMovementQueryPathFollowing();
    virtual void QLastGoalReached();
    virtual void QLastPathInterrupted();
    virtual void QCurrentPathParameter();
    virtual void IsPathing();
    virtual void IsMoving();
    virtual void GetCurrentRequest();
    virtual void GetCurrentPath();
    virtual void GetCurrentGoalAndRadius();
    virtual void GetPathDistance(float& arDistance) const;   // 09
};

// Q14: the interface id has no name in the symbol map
extern char IMovementQueryPathFollowing_TypeString;

class MovementControllerNPC {
public:
    virtual ~MovementControllerNPC();
    virtual void RegisterInterface();
    virtual void Unk02();
    virtual void* QueryInterface(const void* apID);   // 03
};

class TESObjectREFR : public TESForm {
public:
    bool GetInterior() const;
    float GetRelevantWaterHeight() const;

    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 pSinksA_pBuffer;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 pPendingRegistersA_pBuffer;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 pPendingUnregistersA_pBuffer;
    unsigned __int64 unkA0;
    unsigned __int64 unkA8;
    unsigned __int64 unkB0;
    unsigned __int64 pParentCell;
    unsigned __int64 unkC0;
    unsigned __int64 unkC8;
    NiPoint3 location;           // d0
    int unkDC;
    unsigned __int64 data_pObjectReference;
    unsigned __int64 unkE8;
    unsigned __int64 pLoadedData;
    unsigned __int64 pInventoryList;
    unsigned __int64 spExtraList_pPtr;
    unsigned __int64 unk108;
};



class Actor : public TESObjectREFR, public MagicTarget, public IMovementState {
public:
    const NiPoint3& GetLocationOnActor() const;
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;
    // Actor::GetCurrentPathingSolution
    bool GetCurrentPathingSolution(BSTSmartPointer<Container>& arSolution) const;
};

NiPoint3A MakeRearOffsetVector(const Actor& arActor, float afDistance);

extern SettingT<INISettingCollection> bUseCompanionWarping;
extern SettingT<INISettingCollection> bUsePathDerivedCompanionWarping;
extern SettingT<INISettingCollection> fMinPathDistanceForCompanionWarping;
extern SettingT<INISettingCollection> fMaxPathDistanceForCompanionWarping;
extern SettingT<INISettingCollection> fCriticalPathDistanceForCompanionWarping;
extern SettingT<INISettingCollection> fDistanceModForInteriorCompanionWarping;

class CompanionWarpUtil {
public:
    bool CheckDistancesWarpRequest(const Actor& aWarpSubject, const Actor& aWarpToTarget, bool aCheckLOS);

private:
    bool ProcessWarpRequestInternal(const Actor& aWarpSubject, const Actor& aWarpToTarget, NiPoint3A& arOffset, bool abFlag);
    bool ProcessWarpRequestUsingPathInternal(const Actor& aWarpSubject, const Actor& aWarpToTarget, float afPathDistance, bool aCheckLOS);

public:
    float PathToStraightLineFailRatio;       // 00
    unsigned short FailCount;                // 04
    unsigned short FailThreshold;            // 06
    unsigned short FramesToSkip;             // 08
    unsigned short FramesToWaitAfterWarp;    // 0a
};

// src: PC_PDB_2019 0x140837680
bool CompanionWarpUtil::CheckDistancesWarpRequest(const Actor& aWarpSubject, const Actor& aWarpToTarget, bool aCheckLOS)
{
    bool bResult = false;
    if (PathToStraightLineFailRatio < FLT_MAX && bUseCompanionWarping.uValue.b) {
        NiPoint3A warpTargetPoint = aWarpToTarget.GetLocationOnActor();
        {
            float pathDistance = 0.0f;
            if (aWarpSubject.QMovementControllerNPC()) {
                IMovementQueryPathFollowing* pInterface = static_cast<IMovementQueryPathFollowing*>(
                    aWarpSubject.QMovementControllerNPC()->QueryInterface(&IMovementQueryPathFollowing_TypeString));
                if (pInterface)
                    pInterface->GetPathDistance(pathDistance);
            }
            // the game keeps a by-value copy of the queried distance in its own stack slot
            const float& fPathDistance = +pathDistance;
            float fStraightDistance = (NiPoint3A(aWarpSubject.GetLocationOnActor()) - warpTargetPoint).Length();
            fStraightDistance = fStraightDistance > 10.0f ? fStraightDistance : 10.0f;
            float fRatio = 0.0f;
            if (fPathDistance > 0.0f)
                fRatio = fPathDistance / fStraightDistance;

            float fMaxDistance = fMaxPathDistanceForCompanionWarping.uValue.f;
            float fMinDistance = fMinPathDistanceForCompanionWarping.uValue.f;
            float fCriticalDistance = fCriticalPathDistanceForCompanionWarping.uValue.f;
            if (aWarpToTarget.GetInterior()) {
                fMaxDistance *= fDistanceModForInteriorCompanionWarping.uValue.f;
                fMinDistance *= fDistanceModForInteriorCompanionWarping.uValue.f;
                fCriticalDistance *= fDistanceModForInteriorCompanionWarping.uValue.f;
            }

            bool bCritical = fPathDistance > fCriticalDistance || fStraightDistance > fCriticalDistance;
            if (!(bCritical || fPathDistance > fMaxDistance || fStraightDistance > fMaxDistance
                  || (fPathDistance > fMinDistance && fRatio > PathToStraightLineFailRatio))) {
                FailCount = 0;
                FramesToSkip = FramesToWaitAfterWarp;
            } else {
                FailCount += Max<unsigned short>(1, static_cast<unsigned short>(FailThreshold * 0.4f + 0.5f));
                if (FailCount >= FailThreshold || bCritical) {
                    BSTSmartPointer<Container> pathingSolution;
                    aWarpSubject.GetCurrentPathingSolution(pathingSolution);
                    if (!bCritical && bUsePathDerivedCompanionWarping.uValue.b
                        && !(aWarpToTarget.GetRelevantWaterHeight() > aWarpToTarget.location.z)
                        && !aWarpToTarget.GetInterior() && pathingSolution && pathingSolution->uiNumPoints > 1
                        && aWarpSubject.RequestedMoving()) {
                        bResult = ProcessWarpRequestUsingPathInternal(aWarpSubject, aWarpToTarget, fPathDistance, aCheckLOS);
                    } else {
                        NiPoint3A offsetVector = MakeRearOffsetVector(aWarpToTarget, 400.0f);
                        bResult = ProcessWarpRequestInternal(aWarpSubject, aWarpToTarget, offsetVector, true);
                    }
                }
            }
        }
    }
    return bResult;
}
}   // namespace ns_CompanionWarpUtil_CheckDistancesWarpRequest

// @f4 0x142a6e770  game/ai/BGSProcedureCompanionUtils.cpp:67
namespace ns_init_bUseCompanionWarping {
// src: PC_PDB_2019 0x142a6e770: bUseCompanionWarping. One definition, two functions: its dynamic initializer 0x142a6e770 and its atexit
// destructor 0x142bc3800.
SettingT<INISettingCollection> bUseCompanionWarping("bUseCompanionWarping:Pathfinding", true);
}   // namespace ns_init_bUseCompanionWarping

// @f4 0x142a6e7d0  game/ai/BGSProcedureCompanionUtils.cpp:68
// src: PC_PDB_2019 0x142a6e7d0: bUsePathDerivedCompanionWarping. One definition, two functions: its dynamic initializer 0x142a6e7d0 and its atexit
// destructor 0x142bc3840.
SettingT<INISettingCollection> bUsePathDerivedCompanionWarping("bUsePathDerivedCompanionWarping:Pathfinding", true);

// @f4 0x142a6e850  game/ai/BGSProcedureCompanionUtils.cpp:71
namespace ns_init_fCriticalPathDistanceForCompanionWarping {
// src: PC_PDB_2019 0x142a6e850: fCriticalPathDistanceForCompanionWarping. One definition, two functions: its dynamic initializer 0x142a6e850 and its atexit
// destructor 0x142bc3880.
SettingT<INISettingCollection> fCriticalPathDistanceForCompanionWarping("fCriticalPathDistanceForCompanionWarping:Pathfinding", 6000.0f);
}   // namespace ns_init_fCriticalPathDistanceForCompanionWarping

// @f4 0x142bc3800
// src: PC_PDB_2019 0x142a6e770: bUseCompanionWarping. One definition, two functions: its dynamic initializer 0x142a6e770 and its atexit
// destructor 0x142bc3800.
SettingT<INISettingCollection> bUseCompanionWarping("bUseCompanionWarping:Pathfinding", true);

// @f4 0x142bc3840
namespace ns_atexit_bUsePathDerivedCompanionWarping {
// src: PC_PDB_2019 0x142a6e7d0: bUsePathDerivedCompanionWarping. One definition, two functions: its dynamic initializer 0x142a6e7d0 and its atexit
// destructor 0x142bc3840.
SettingT<INISettingCollection> bUsePathDerivedCompanionWarping("bUsePathDerivedCompanionWarping:Pathfinding", true);
}   // namespace ns_atexit_bUsePathDerivedCompanionWarping

// @f4 0x142bc3880
// src: PC_PDB_2019 0x142a6e850: fCriticalPathDistanceForCompanionWarping. One definition, two functions: its dynamic initializer 0x142a6e850 and its atexit
// destructor 0x142bc3880.
SettingT<INISettingCollection> fCriticalPathDistanceForCompanionWarping("fCriticalPathDistanceForCompanionWarping:Pathfinding", 6000.0f);

// @f4 0x142bc38c0
namespace ns_atexit_fDistanceModForInteriorCompanionWarping {
// src: PC_PDB_2019 0x142a6e8c0: fDistanceModForInteriorCompanionWarping. One definition, two functions: its dynamic initializer 0x142a6e8c0 and its atexit
// destructor 0x142bc38c0.
SettingT<INISettingCollection> fDistanceModForInteriorCompanionWarping("fDistanceModForInteriorCompanionWarping:Pathfinding", 0.7f);
}   // namespace ns_atexit_fDistanceModForInteriorCompanionWarping

// @f4 0x142bc3900
// src: PC_PDB_2019 0x142a6e950: fMaxPathDistanceForCompanionWarping. One definition, two functions: its dynamic initializer 0x142a6e950 and its atexit
// destructor 0x142bc3900.
SettingT<INISettingCollection> fMaxPathDistanceForCompanionWarping("fMaxPathDistanceForCompanionWarping:Pathfinding", 4000.0f);

// @f4 0x142bc3940
namespace ns_atexit_fMinPathDistanceForCompanionWarping {
// src: PC_PDB_2019 0x142a6e9c0: fMinPathDistanceForCompanionWarping. One definition, two functions: its dynamic initializer 0x142a6e9c0 and its atexit
// destructor 0x142bc3940.
SettingT<INISettingCollection> fMinPathDistanceForCompanionWarping("fMinPathDistanceForCompanionWarping:Pathfinding", 2000.0f);
}   // namespace ns_atexit_fMinPathDistanceForCompanionWarping

// @f4 0x142bc3980
// src: PC_PDB_2019 0x142a6ea30: fPercentOfPathToJumpForCompanionWarping. One definition, two functions: its dynamic initializer 0x142a6ea30 and its atexit
// destructor 0x142bc3980.
SettingT<INISettingCollection> fPercentOfPathToJumpForCompanionWarping("fPercentOfPathToJumpForCompanionWarping:Pathfinding", 0.7f);

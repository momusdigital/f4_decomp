// src: PC_PDB_2019 0x1411bda40
// CombatBehaviorCoverAdvance::Enter
// Unit: Game/AI/Combat/CombatBehaviorUseCover.cpp (CombatBehaviorUseCover.obj)
//
// Advancing on cover towards the target: the attacker is held for the length of the step and the
// target's last suspected location is taken from the combat state.  The distance left to that
// location decides how far the actor still advances; with the target only suspected the advance
// range is interpolated out of the actor's own optimal ranges.  The cover ranges are clamped to
// what is left of the advance, and when the actor can move there a cover search, its result and a
// path to the cover it finds are created.  The path searches inside the sphere between the actor
// and the target, and - with the target only suspected and the actor off to the side of its aim -
// inside the half space the search heading points into.  With no path the behaviour thread fails
// and ascends.
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "AITimer.h"
#include "AITimeStamp.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "BSHandleRefObject.h"
#include "Setting.h"
#include "NiPointer.h"
#include <intrin.h>
#include <math.h>
#include <type_traits>
#include "shared/BGSSaveGameBuffer.h"
#include "BSPathingLocation.h"

inline void* operator new(size_t, void* apWhere) { return apWhere; }
inline void operator delete(void*, void*) { }

// src: PC_PDB_2019 NiPoint3A  (gamebryo/corelibs/nimain/nipoint3.h): the 16 byte aligned point the
// vector arithmetic runs on.
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() { }
    NiPoint3A(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
    }

    __m128 QValue() const { return _mm_load_ps(&x); }

    NiPoint3A operator-(const NiPoint3A& arPoint) const
    {
        NiPoint3A kResult;
        _mm_store_ps(&kResult.x, _mm_sub_ps(QValue(), arPoint.QValue()));
        return kResult;
    }

    NiPoint3A operator+(const NiPoint3A& arPoint) const
    {
        NiPoint3A kResult;
        _mm_store_ps(&kResult.x, _mm_add_ps(QValue(), arPoint.QValue()));
        return kResult;
    }

    NiPoint3A operator*(float afScalar) const
    {
        NiPoint3A kResult;
        _mm_store_ps(&kResult.x, _mm_mul_ps(QValue(), _mm_set1_ps(afScalar)));
        return kResult;
    }
};

// src: PC_PDB_2019 CombatRange  (game/ai/combat/combatdefs.h)
class CombatRange
{
public:
    CombatRange() : fMinRange(0.0f), fMaxRange(0.0f) { }

    // The band cannot reach past a range the actor has no reason to cover at.
    inline void LimitTo(float afMaxRange)
    {
        if (fMaxRange >= afMaxRange)
            fMaxRange = afMaxRange;
        if (fMinRange >= fMaxRange)
            fMinRange = fMaxRange;
    }

    float fMinRange;
    float fMaxRange;
};

// src: PC_PDB_2019 CombatFlagsT<T>  (game/ai/combat/combatdefs.h)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) { }

    T Flags;
};



// src: PC_PDB_2019 BSUntypedPointerHandle<21,5>  (bscore/bspointerhandlemanager.h)
template <unsigned int FREE_LIST_BITS, unsigned int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) { }
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) { }
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arHandle)
    {
        iBits = arHandle.iBits;
        return *this;
    }

    unsigned int iBits;
};

template <class T, class H>
class BSPointerHandle : public H
{
public:
    BSPointerHandle() { }
    BSPointerHandle(const BSPointerHandle& arHandle) : H(arHandle) { }
    BSPointerHandle& operator=(const BSPointerHandle& arHandle)
    {
        H::operator=(arHandle);
        return *this;
    }
};

class Actor;

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class HandleManager;

// One slot of the handle manager's table: the age and in-use bits of the handle, and the object.
struct HandleEntry
{
    unsigned int uiBits;             // +0x00
    BSHandleRefObject* pObject;      // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // HandleManager's handle table

template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870 (inline in the engine header; the game keeps an out-of-line copy)
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle,
                                NiPointer<T>& aspObject)
    {
        const unsigned int uiHandle = ahHandle.iBits;
        if (uiHandle)
        {
            const unsigned int uiIndex = uiHandle & 0x1fffff;
            const unsigned int uiAge = uiHandle & 0x3e00000;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3e00000) != uiAge
                || (aspObject->m_uiRefCount >> 11) != uiIndex)
            {
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

// src: modding community form layout
class TESForm
{
public:
    virtual ~TESForm();

    uint64_t SourceFiles_pArray;
    uint64_t unk010;
    uint64_t unk018;
};

class TESBoundObject;

// The reference's angle and world position, the 16 byte aligned pair every vector expression on an
// actor reads.
struct OBJ_REFR
{
    NiPoint3A Angle;                // +0x00
    NiPoint3A Location;             // +0x10
    TESBoundObject* pBoundObject;   // +0x20
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    std::aligned_storage<0x90, 8>::type ReferenceData;   // +0x030
    OBJ_REFR data;                                       // +0x0c0
    std::aligned_storage<0x28, 8>::type MoveData;        // +0x0e8
};

class MagicTarget
{
public:
    virtual ~MagicTarget();

    uint64_t pPostUpdateDispelList;
    uint64_t unk010;
};

class IMovementState
{
public:
    virtual ~IMovementState();
};

// src: PC_PDB_2019 ActorState  (game/ai/actorstate.h)
class ActorState : public IMovementState
{
public:
    unsigned int nStateFlags;
    unsigned int uiStateFlags;
};

// src: PC_PDB_2019 Actor  (game/ai/actor.h)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    float GetAimHeading() const;        // 0x140db6ec0
};

// A cached pointer, or the handle to look it up by when there is no cached pointer.
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apPointer, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahHandle)
        : pPointer(apPointer), hHandle(apPointer ? BSUntypedPointerHandle_21_5_hNull : ahHandle) { }

    T* pPointer;                                                   // +0x00
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hHandle;    // +0x08
};

// Holds the object of a CombatHandlePtrProxy alive while it is used.
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.iBits)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
            pPointer = spPointer;
        }
        else
        {
            pPointer = arProxy.pPointer;
        }
    }

    operator T*() const { return pPointer; }
    T* operator->() const { return pPointer; }

    NiPointer<T> spPointer;   // +0x00
    T* pPointer;              // +0x08
};


class CombatState;
class CombatInventory;
class CombatBehaviorController;

// src: PC_PDB_2019 CombatController  (game/ai/combat/combatcontroller.h)
class CombatController
{
public:
    std::aligned_storage<0x40, 8>::type EventSource;         // +0x000
    uint64_t pCombatGroup;                                   // +0x040
    CombatState* pCombatState;                               // +0x048
    CombatInventory* pCombatInventory;                       // +0x050
    uint64_t pCombatBlackboard;                              // +0x058
    CombatBehaviorController* pBehaviorController;           // +0x060
    ActorHandle hAttacker;                                   // +0x068
    ActorHandle hTarget;                                     // +0x06c
    std::aligned_storage<0x108, 8>::type TargetData;         // +0x070
    NiPointer<Actor> spCachedAttacker;                       // +0x178
    NiPointer<Actor> spCachedTarget;                         // +0x180

    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker);
    }

    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedTarget, hTarget);
    }
};

// src: PC_PDB_2019 CombatState  (game/ai/combat/combatstate.h)
class CombatState
{
public:
    bool GetTargetLastSuspectedLocation(NiPoint3& arLocation) const;    // 0x14108d640

    std::aligned_storage<0x20, 8>::type TargetData;     // +0x00
    unsigned short unk020;                              // +0x20
    bool bTargetLocationSuspected;                      // +0x22
};

// src: PC_PDB_2019 CombatInventory  (game/ai/combat/combatinventory.h)
class CombatInventory
{
public:
    std::aligned_storage<0x1b0, 8>::type ItemData;      // +0x000
    float fMaxRange;                                    // +0x1b0
    float fOptimalMinRange;                             // +0x1b4
    float fOptimalMaxRange;                             // +0x1b8
    float fActorExtents;                                // +0x1bc
    float fActorCollisionExtents;                       // +0x1c0
    float fEffectiveDistanceMin;                        // +0x1c4
    float fEffectiveDistanceMax;                        // +0x1c8
    float fMaximumOffensiveRange;                       // +0x1cc
    float fMaximumOptimalOffensiveRange;                // +0x1d0
    float fMinimumRange;                                // +0x1d4
    float fOptimalRangeMult;                            // +0x1d8
    float fDetectionRange;                              // +0x1dc
};

class BGSLoadGameBuffer;

// src: PC_PDB_2019 CombatObject  (game/ai/combat/combatobject.h)
class CombatObject : public NiRefObject
{
public:
    // Drops one reference and leaves the object alone; returns the count left.
    unsigned int ReleaseRef()
    {
        return static_cast<unsigned int>(_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)));
    }

    void Destroy() { DeleteThis(); }

    virtual int GetObjectType() const;
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
    virtual void Update();
    virtual void Queue();
};

class CombatPathingRequest;

// src: PC_PDB_2019 CombatPath  (game/ai/combat/combatpath.h)
class CombatPath : public CombatObject
{
public:
    virtual void Start();
    virtual void Unk_008();
    virtual bool GetPathDestination(BSPathingLocation& arDestination) const;
    virtual bool GetPathDistance(float& arfDistance) const;
    virtual bool CheckFinalPathSegment() const;
    virtual bool CalculatePathLocation(float afDistance, NiPoint3& arLocation) const;
    virtual void Unk_013();
    virtual void Unk_014();
    virtual void SetAccelerationDecelerationMult(float afAcceleration, float afDeceleration);
    virtual void GetPathRequest();
    virtual CombatPathingRequest* GetPathingRequest();
};

class CombatAimController;
class CombatCoverLocation;
class CombatCoverSearchResult;

// src: PC_PDB_2019 CombatCoverSearchData  (game/ai/combat/combatcoverutilities.h)
class CombatCoverSearchData
{
public:
    CombatCoverSearchData(CombatController* apController, CombatFlagsT<int> aFlags,
                          const CombatRange& arOptimalRange,
                          const CombatRange& arMaximumRange);   // 0x1410090e0
    ~CombatCoverSearchData();                                   // 0x141009a60

    ActorHandle hActor;                                 // +0x00
    CombatFlagsT<int> Flags;                            // +0x04
    CombatRange OptimalRange;                           // +0x08
    CombatRange MaximumRange;                           // +0x10
    float fActorRadius;                                 // +0x18
    float fActorHighAttackOffset;                       // +0x1c
    float fActorLowAttackOffset;                        // +0x20
    float fActorSpeed;                                  // +0x24
    unsigned char ucCoverHeightArray[8];                // +0x28
    NiPoint3 ActorLocation;                             // +0x30
    NiPoint3 ThreatLocation;                            // +0x3c
    NiPoint3 ThreatAimLocation;                         // +0x48
    unsigned int unk054;                                // +0x54
    std::aligned_storage<0x18, 8>::type SecondaryThreatArray;   // +0x58
    NiPointer<CombatAimController> spAimController;     // +0x70

private:
    CombatCoverSearchData(const CombatCoverSearchData&);
    CombatCoverSearchData& operator=(const CombatCoverSearchData&);
};

class CombatPathingSearchArea;

// src: PC_PDB_2019 CombatCoverSearch  (game/ai/combat/combatcoverutilities.h)
class CombatCoverSearch : public CombatObject
{
public:
    CombatCoverSearch(const CombatCoverSearchData& arSearchData);   // 0x14100aa20

    CombatCoverSearchData SearchData;                               // +0x010
    std::aligned_storage<0x18, 8>::type CoverEdgeArray;             // +0x088
    std::aligned_storage<0x18, 8>::type CoverEdgeSegmentArray;      // +0x0a0
    std::aligned_storage<0x18, 8>::type CoverEdgeLocationArray;     // +0x0b8
    std::aligned_storage<0x30, 8>::type CoverKeySet;                // +0x0d0
    std::aligned_storage<0x30, 8>::type CoverLocationKeySet;        // +0x100
    CombatCoverSearchResult* pCoverSearchResult;                    // +0x130
    const CombatPathingRequest* pRequest;                           // +0x138
    NiPointer<CombatPathingSearchArea> spSearchArea;                // +0x140
    unsigned int eResult;                                           // +0x148
    NiPoint3 CoverLocation;                                         // +0x14c
    NiPoint3 CurrentLocation;                                       // +0x158
    float fCurrentDistance;                                         // +0x164
    float fCurrentCoverOffset;                                      // +0x168
    unsigned int uiResultLockCount;                                 // +0x16c
    unsigned int uiResultLockOwner;                                 // +0x170
};


// src: PC_PDB_2019 CombatCoverSearchResult  (game/ai/combat/combatcoverutilities.h)
class CombatCoverSearchResult : public CombatObject
{
public:
    CombatCoverSearchResult(CombatCoverSearch* apCoverSearch);   // 0x14100b510

    NiPointer<CombatCoverSearch> spCoverSearch;         // +0x10
    NiPointer<CombatCoverLocation> spCoverLocation;     // +0x18
};

class CombatNavmeshSearch;

// src: PC_PDB_2019 CombatPathingGoalPolicy  (game/ai/combat/combatpathingpolicies.h)
class CombatPathingGoalPolicy
{
public:
    CombatPathingGoalPolicy() : pSearch(0) { }

    CombatNavmeshSearch* pSearch;                       // +0x00
};

// src: PC_PDB_2019 CombatPathingGoalPolicyFindCover  (game/ai/combat/combatcoverutilities.h)
class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy
{
public:
    CombatPathingGoalPolicyFindCover(CombatCoverSearch* apCoverSearch)
        : pCoverSearch(apCoverSearch)
    {
        if (pCoverSearch)
            pCoverSearch->IncRefCount();
    }

    ~CombatPathingGoalPolicyFindCover()
    {
        if (pCoverSearch)
        {
            if (pCoverSearch->ReleaseRef() == 0)
                pCoverSearch->Destroy();
        }
    }

    CombatCoverSearch* pCoverSearch;         // +0x08
};

// The shape kinds a search area can be given: the sphere the cover search runs inside, and the
// half space in front of the target.
extern const unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
extern const unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_HalfSpace_uiShapeType;

// src: PC_PDB_2019 CombatMathUtilities  (game/ai/combat/combatmathutilities.h)
class CombatMathUtilities
{
public:
    class Shape
    {
    public:
        Shape(unsigned char aucType) : usID(0), ucType(aucType), Flags(0) { }

        unsigned short usID;                  // +0x00
        unsigned char ucType;                 // +0x02
        char Flags;                           // +0x03
    };

    // CombatMathUtilities::Plane, under a different name here: a shared header already has a
    // Plane of its own (hkcdPlanarGeometryPrimitives::Plane).
    class PlaneShape
    {
    public:
        PlaneShape() { }

        NiPoint3 Normal;                      // +0x00
        float fPosition;                      // +0x0c
    };

    class HalfSpace : public Shape
    {
    public:
        HalfSpace() : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_HalfSpace_uiShapeType) { }

        PlaneShape m_Plane;                   // +0x04
        NiPoint3 Point;                       // +0x14
    };

    class Sphere : public Shape
    {
    public:
        Sphere() : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType) { }

        NiPoint3 Point;                       // +0x04
        float fRadius;                        // +0x10
    };

    // A shape of any kind, kept by value in a block big enough for the largest one.
    class GenericShape
    {
    public:
        template <class T>
        GenericShape(const T& arShape)
        {
            memcpy_s(pBuffer, uiMaxShapeSize, &arShape, sizeof(T));
        }

        static const unsigned int uiMaxShapeSize = 160;

        unsigned char pBuffer[uiMaxShapeSize];
    };
};

// src: PC_PDB_2019 CombatPathingRequest  (game/ai/combat/combatpathingrequest.h)
class CombatPathingRequest
{
public:
    void AddSearchArea(const CombatMathUtilities::GenericShape& arShape, unsigned short ausID,
                       bool abExclude);                 // 0x1411edee0
};

// src: PC_PDB_2019 CombatBehaviorStack  (game/ai/combat/combatbehaviorstack.h)
class CombatBehaviorStack
{
public:
    unsigned char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiSize;
};

class CombatBehaviorTreeNode;

// src: PC_PDB_2019 CombatBehaviorThread  (game/ai/combat/combatbehaviorthread.h)
class CombatBehaviorThread
{
public:
    static CombatBehaviorThread* GetCurrentThread();

    void SetFailed(bool abFailed);      // 0x1410c7fd0
    void Ascend();                      // 0x1410c7be0

    CombatBehaviorStack Stack;                                  // +0x000
    std::aligned_storage<0x110, 8>::type StackFrameArray;       // +0x010
    unsigned int uiStackPosition;                               // +0x120
    unsigned int unk124;
    std::aligned_storage<0x10, 8>::type ContextPtr;             // +0x128
    const CombatBehaviorTreeNode* pCurrentNode;                 // +0x138
    const CombatBehaviorTreeNode* pPreviousNode;                // +0x140
    int eStatus;                                                // +0x148
    int eState;                                                 // +0x14c
    CombatFlagsT<int> Flags;                                    // +0x150
    unsigned int uiThreadID;                                    // +0x154
    CombatBehaviorController* pController;                      // +0x158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

inline CombatBehaviorThread* CombatBehaviorThread::GetCurrentThread()
{
    return CombatBehaviorController_pCurrentThread;
}

// src: PC_PDB_2019 CombatBehaviorController  (game/ai/combat/combatbehaviorcontroller.h)
class CombatBehaviorController
{
public:
    std::aligned_storage<0x68, 8>::type ControllerData;      // +0x000
    CombatController* pCombatController;                     // +0x068
};


class CombatBehaviorAccessors
{
public:
    static CombatController* GetCombatController()
    {
        return CombatBehaviorThread::GetCurrentThread()->pController->pCombatController;
    }


    // src: PC_PDB_2019 0x140870280
    static void Fail()
    {
        CombatBehaviorThread* const pThread = CombatBehaviorThread::GetCurrentThread();
        pThread->SetFailed(true);
        pThread->Ascend();
    }
};

class CombatAIFormulas
{
public:
    static void CalcOptimalRanges(Actor* apActor, const NiPoint3& arLocation,
                                  CombatRange& arRange);                    // 0x141241570
    static void CalcCoverRanges(Actor* apActor, const NiPoint3& arLocation,
                                CombatRange& arRange);                      // 0x14123cb40
    static float Interpolate(float afFactor, float afMin, float afMax);      // 0x14123ba30
};

class CombatPathUtilities
{
public:
    template <class TGoal>
    static CombatPath* CreateGenericPath(Actor* apActor, const TGoal& arGoal,
                                         CombatFlagsT<__int64> aFlags);      // 0x141140c60
};

// CombatController::CheckMovement.
bool CombatController_CheckMovement_NiPoint3(CombatController* apController, const NiPoint3& arLocation, float afRange);

// CombatPath::SetSearchRadius and CombatPath::SetSearchDistance under the placeholder names the
// resolved by symbol address.
void CombatPath_SetSearchRadius(CombatPath* apPath, float afSearchRadius);
void CombatPath_SetSearchDistance(CombatPath* apPath, float afSearchDistance);

// The degree, the right angle, the half turn, and the zero vector the search normal starts from.
extern const float real_3f800000;       // one
extern const float real_bf800000;       // minus one
extern const float real_40490fdb;       // pi
extern const float real_c0490fdb;       // minus pi
extern const float TWOPI_CombatBehaviorUseCover;       // two pi
extern const float DEG_1_CombatBehaviorUseCover;       // DEG_1
extern const float DEG_90_CombatBehaviorUseCover;       // DEG_90
extern const float DEG_180_CombatBehaviorUseCover;       // DEG_180
extern const NiPoint3 NiPoint3_ZERO;

// Where the actor advances to: the range it interpolates out of its own optimal ranges, how much
// of the distance left it keeps, and the offsets the cover search's radius, distance and centre
// are built from.
extern SettingT<GameSettingCollection> fCombatCoverAdvanceOptimalRangeMult;
extern SettingT<GameSettingCollection> fCombatCoverAdvanceMinAdvanceDistanceMin;
extern SettingT<GameSettingCollection> fCombatCoverAdvanceMinAdvanceDistanceMax;
extern SettingT<GameSettingCollection> fCombatCoverAdvanceSearchRadiusOffset;
extern SettingT<GameSettingCollection> fCombatCoverAdvanceSearchDistanceOffset;
extern SettingT<GameSettingCollection> fCombatCoverAdvanceSearchCenterOffset;
extern SettingT<GameSettingCollection> fCombatCoverAdvanceTargetAimAngle;

// The search area the path's request is cut down to.
inline void AddPathSearchArea(CombatPath* apPath,
                                     const CombatMathUtilities::GenericShape& arShape)
{
    apPath->GetPathingRequest()->AddSearchArea(arShape, 0, false);
}

// The sphere the cover search runs inside: the ground between the actor and the target.
inline CombatMathUtilities::Sphere BuildSearchSphere(const NiPoint3& arCenter,
                                                            float afRadius)
{
    CombatMathUtilities::Sphere kSphere;
    kSphere.fRadius = afRadius;
    kSphere.Point = arCenter;
    return kSphere;
}

// The half space the cover search is cut down to: the plane through the target's location whose
// normal the search heading points along.
inline CombatMathUtilities::HalfSpace BuildSearchHalfSpace(float afSearchHeading,
                                                                  const NiPoint3& arPoint)
{
    CombatMathUtilities::HalfSpace kHalfSpace;
    kHalfSpace.m_Plane.Normal = NiPoint3_ZERO;
    kHalfSpace.m_Plane.Normal.x = sinf(afSearchHeading);
    kHalfSpace.m_Plane.Normal.y = cosf(afSearchHeading);
    kHalfSpace.m_Plane.fPosition = kHalfSpace.m_Plane.Normal.Dot(arPoint);
    kHalfSpace.Point = arPoint;
    return kHalfSpace;
}

// game/ai/combat/combatbehavior.h
class CombatBehavior : public CombatBehaviorAccessors
{
};

// game/ai/combat/combatbehaviorcontext.h
class CombatBehaviorAction : public CombatBehavior
{
};

template <class TContext, class TParent>
class CombatBehaviorContextChild : public TParent
{
};

template <class TContext>
class CombatBehaviorContextAction
    : public CombatBehaviorContextChild<TContext, CombatBehaviorAction>
{
};

class CombatBehaviorContextCover;
class CombatSuppressiveFireBehavior;

// src: PC_PDB_2019 CombatBehaviorFindCover  (game/ai/combat/combatbehaviorusecover.h)
class CombatBehaviorFindCover : public CombatBehaviorContextAction<CombatBehaviorContextCover>
{
public:
    NiPointer<CombatPath> spPath;                                       // +0x00
    NiPointer<CombatCoverSearch> spCoverSearch;                         // +0x08
    NiPointer<CombatCoverSearchResult> spCoverSearchResult;             // +0x10
    NiPointer<CombatCoverLocation> spCoverLocation;                     // +0x18
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior; // +0x20
    AITimer CheckCoverLocationTimer;                                    // +0x28
    float fSearchRadius;                                                // +0x30

protected:
    void QueuePath();                                                   // 0x1411bd670
};

// src: PC_PDB_2019 CombatBehaviorCoverAdvance  (game/ai/combat/combatbehaviorusecover.h)
class CombatBehaviorCoverAdvance : public CombatBehaviorFindCover
{
public:
    void Enter();
};

// src: PC_PDB_2019 0x1411bda40
void CombatBehaviorCoverAdvance::Enter()
{
    CombatHandlePtr<Actor> spattacker(GetCombatController()->GetAttacker());

    CombatController* const pController = GetCombatController();
    NiPoint3 targetLocation;
    if (pController->pCombatState->GetTargetLastSuspectedLocation(targetLocation))
    {
        Actor* const pattacker = spattacker;
        CombatRange optimalRange;
        CombatAIFormulas::CalcOptimalRanges(pattacker, targetLocation, optimalRange);

        NiPoint3 targetVec = pattacker->data.Location - NiPoint3A(targetLocation);
        const float fDistanceSquared = targetVec.Dot(targetVec);

        const bool bTargetSuspected = pController->pCombatState->bTargetLocationSuspected;
        const bool bWithinDetectionRange = bTargetSuspected
            && fDistanceSquared < pController->pCombatInventory->fDetectionRange
                * pController->pCombatInventory->fDetectionRange;

        const float fAdvanceRange = bTargetSuspected
            ? CombatAIFormulas::Interpolate(fCombatCoverAdvanceOptimalRangeMult.uValue.f,
                                            optimalRange.fMinRange, optimalRange.fMaxRange)
            : fCombatCoverAdvanceMinAdvanceDistanceMin.uValue.f;

        if (fDistanceSquared >= fAdvanceRange * fAdvanceRange)
        {
            const float fDistance = sqrtf(fDistanceSquared);
            float fAdvanceDistance;
            if (bWithinDetectionRange)
                fAdvanceDistance =
                    fDistance - fCombatCoverAdvanceMinAdvanceDistanceMin.uValue.f;
            else
                fAdvanceDistance =
                    fDistance - fCombatCoverAdvanceMinAdvanceDistanceMax.uValue.f;
            if (!(fAdvanceDistance > 0.0f))
                fAdvanceDistance = 0.0f;

            CombatRange coverRange;
            CombatRange maximumCoverRange;
            CombatAIFormulas::CalcCoverRanges(spattacker, targetLocation, coverRange);
            coverRange.LimitTo(fAdvanceDistance);

            float fMaximumRange = pController->pCombatInventory->fMaxRange;
            if (fMaximumRange >= fAdvanceDistance)
                fMaximumRange = fAdvanceDistance;
            maximumCoverRange.fMinRange = coverRange.fMinRange;
            maximumCoverRange.fMaxRange = fMaximumRange;

            if (CombatController_CheckMovement_NiPoint3(GetCombatController(), targetLocation, fMaximumRange))
            {
                void* const pSearchStorage =
                    MemoryManager::Instance().Allocate(sizeof(CombatCoverSearch), 0, false);
                spCoverSearch = pSearchStorage != 0
                    ? new (pSearchStorage) CombatCoverSearch(CombatCoverSearchData(
                          GetCombatController(), 0x201, coverRange, maximumCoverRange))
                    : 0;

                void* const pResultStorage = MemoryManager::Instance().Allocate(
                    sizeof(CombatCoverSearchResult), 0, false);
                spCoverSearchResult = pResultStorage != 0
                    ? new (pResultStorage) CombatCoverSearchResult(spCoverSearch)
                    : 0;

                CombatPathingGoalPolicyFindCover coverGoal(spCoverSearch);

                spPath = CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicyFindCover>(
                    spattacker, coverGoal, 5);
                CombatPath_SetSearchRadius(spPath,
                              fCombatCoverAdvanceSearchRadiusOffset.uValue.f + fDistance);
                CombatPath_SetSearchDistance(spPath,
                              fCombatCoverAdvanceSearchDistanceOffset.uValue.f + fDistance);

                AddPathSearchArea(spPath,
                                  CombatMathUtilities::GenericShape(BuildSearchSphere(
                                      (spattacker->data.Location + NiPoint3A(targetLocation))
                                          * 0.5f,
                                      fDistance * 0.5f
                                          + fCombatCoverAdvanceSearchCenterOffset.uValue.f)));

                if (bTargetSuspected)
                {
                    CombatHandlePtr<Actor> sptarget(GetCombatController()->GetTarget());

                    const float fTargetHeading = sptarget->GetAimHeading();
                    float fHeadingDelta = targetVec.GetZAngleFromVector() - fTargetHeading;
                    float fSearchDirection = 0.0f;

                    if (fHeadingDelta != 0.0f)
                    {
                        fSearchDirection = real_3f800000;

                        if (fHeadingDelta < 0.0f)
                        {
                            if (fHeadingDelta > real_c0490fdb)
                            {
                                fHeadingDelta = -fHeadingDelta;
                                fSearchDirection = real_bf800000;
                            }
                            else
                            {
                                fHeadingDelta = fHeadingDelta + TWOPI_CombatBehaviorUseCover;
                            }
                        }
                        else
                        {
                            if (fHeadingDelta > real_40490fdb)
                            {
                                fHeadingDelta = TWOPI_CombatBehaviorUseCover - fHeadingDelta;
                                fSearchDirection = real_bf800000;
                            }
                        }
                    }

                    fHeadingDelta = fabsf(fHeadingDelta);

                    const float fTargetAimAngle =
                        fCombatCoverAdvanceTargetAimAngle.uValue.f * DEG_1_CombatBehaviorUseCover;
                    if (fHeadingDelta > fTargetAimAngle && fHeadingDelta < DEG_90_CombatBehaviorUseCover)
                    {
                        const float fSearchHeading =
                            (fTargetAimAngle + DEG_90_CombatBehaviorUseCover) * fSearchDirection + fTargetHeading
                            + DEG_180_CombatBehaviorUseCover;

                        AddPathSearchArea(spPath,
                                          CombatMathUtilities::GenericShape(
                                              BuildSearchHalfSpace(fSearchHeading,
                                                                   targetLocation)));
                    }
                }

                QueuePath();
            }
        }
    }

    if (!spPath)
        Fail();
}

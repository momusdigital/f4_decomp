// Functions of game/ai/combat/CombatGroup in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "AITimer.h"
#include "BSSpinLock.h"
#include "BSReadWriteLock.h"
#include "Setting.h"
#include <math.h>
#include "shared/BSAutoLockReadLockPolicy.h"
#include "TESObjectREFR.h"
#include "BSPathingLocation.h"
#include "TESForm.h"
#include "NiPointer.h"
#include "shared/CombatTarget.h"
#include "shared/CombatMember.h"
#include "types/BGSWorldLocation.h"
#include "types/BSPathingLOSGridMap.h"
#include "types/CombatController.h"
#include "types/CombatGroupDetectionListener.h"
#include "types/CombatBlackboard.h"
#include "types/CombatSearchDoor.h"

// @f4 0x14102d2e0  game/ai/combat/CombatGroup.cpp:3400
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_CombatGroup_FindSearchLocation {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PDB 1.10.155 (the class, size 4, and its float member; the conversion to float stands in for the header's comparison form)
class AITimeStamp
{
public:
    operator float() const { return fTimeStamp; }
    float fTimeStamp;
};

// src: PC_PDB_2019 0x14102d2e0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, parameter and enumeration names, bases, layouts and template
// arguments of the stand-in types; template parameter names are ours; untouched ranges are gaps named
// by their offset)

// .data tables with no name in the shared map: the per-type score settings and the per-priority thresholds
// (src: PDB 1.10.155, pCombatSearchLocationScoreArray and pCombatSearchLocationPriorityScoreArray)
extern SettingT<GameSettingCollection>* pCombatSearchLocationScoreArray[4];
extern SettingT<GameSettingCollection>* pCombatSearchLocationPriorityScoreArray[4];

// The current AI time (src: PDB 1.10.155, AITimer::fTimer): a .data float with no name in the shared map.
extern float AITimer_fTimer;

// The timestamp validity bounds: .rdata floats with no name in the shared map.
extern float real_7f7fffff;
extern const float real_bf800000;

// src: PDB 1.10.155 (the copy constructor)
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
    const BSPointerHandle& operator=(const BSPointerHandle& arOther)
    {
        static_cast<Handle&>(*this) = arOther;
        return *this;
    }
};


// src: PDB 1.10.155 (base, the member at its offset, the size, 0x490; the handle and radius accessors)
class Actor : public TESObjectREFR
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorHandle();
    float GetRadius() const;

    uint8_t unknown110[0x328 - 0x110];
    class CombatController* pCombatController;  // 328
    uint8_t unknown330[0x160];
};

// The threat map singleton's instance pointer (src: PDB 1.10.155): a .data pointer with no name in the
// shared map, read where the code calls the singleton.
extern class CombatThreatMap* BSTSingletonSDMBase_pinstanceS_CombatThreatMap;



// src: PDB 1.10.155 (the constructor, member)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags);

    T Flags;
};

// src: PDB 1.10.155 (the class, the enumerations TYPE and PRIORITY with their enumerators, members at
// their offsets, the size, 0x30)
class CombatSearchLocation
{
public:
    enum TYPE
    {
        ALERT_TARGET = 0,
        LOST_TARGET = 1,
        DETECTION_EVENT = 2,
        ATTACK_LOCATION = 3,
        TYPE_COUNT = 4
    };

    enum PRIORITY
    {
        NONE = 0,
        STANDARD = 1,
        IMPORTANT = 2,
        CRITICAL = 3,
        PRIORITY_COUNT = 4
    };

    CombatSearchLocation(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, const BGSWorldLocation& arWorldLoc, CombatSearchLocation::TYPE aeType, float afRadius, AITimeStamp afTimeStamp);
    CombatSearchLocation();

    float GetBaseScore() const;
    float GetScore() const;
    bool QValid() const { return fTimeStamp.fTimeStamp > -3.402823466e38f && fTimeStamp.fTimeStamp < real_7f7fffff; }
    AITimeStamp QTimeStamp() const { return fTimeStamp; }

    BGSWorldLocation WorldLoc;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    TYPE eType;
    AITimeStamp fTimeStamp;
    float fRadius;
    CombatFlagsT<int> Flags;
};

// src: PDB 1.10.155 (the class template over the kit's allocator and base: QSize, operator[])
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    unsigned int QSize() const { return size; }

    T& operator[](unsigned int auiIndex) { return this->QBuffer()[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }
};


class CombatThreatMap
{
public:
    bool CheckLocationForThreats(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, const NiPoint3& arLocation, float afRadius, float afStartTime) const;

    uint8_t unknown000[0x48];
};

class CombatPath
{
public:
    enum SPEED
    {
        SPEED_NONE = 0,
        SPEED_WALK = 1,
        SPEED_FAST_WALK = 2,
        SPEED_JOG = 3,
        SPEED_SLOW_RUN = 4,
        SPEED_RUN = 5,
        SPEED_FAST_RUN = 6,
        SPEED_SPRINT = 7,
        SPEED_COUNT = 8
    };

    // src: PC_PDB_2019 0x1411dac00 (parameter names)
    static float CalculateSpeed(Actor* apActor, SPEED aeSpeed);
};

class CombatUtilities
{
public:
    // src: PC_PDB_2019 0x1410b6b10 (parameter names)
    static float CalculateDistanceSquared(const TESObjectREFR* apRef, const NiPoint3& arLocation);
};

class CombatCluster;
template <class T> struct BSTSmartPointerIntrusiveRefCount;


template <class T, template <class> class U>
class BSTSmartPointer
{
public:
    T* pPtr;
};


// src: PDB 1.10.155 (the class, members at their offsets, the size, 0x128)
class CombatGroup
{
public:
    bool FindSearchLocation(Actor* apMember, unsigned int auiMinPriority, CombatSearchLocation& arSearchLocation, float afMinTime, float afMaxTime) const;

    unsigned int uiGroupID;
    unsigned int uiGroupNum;
    BSTArray<CombatTarget, BSTArrayHeapAllocator> TargetArray;
    BSTArray<CombatMember, BSTArrayHeapAllocator> MemberArray;
    NiPointer<CombatGroupDetectionListener> spDetectionListener;
    BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator> ClusterArray;
    AITimer CombatStrengthTimer;
    AITimer UpdateTimer;
    AITimer CombatMusicUpdateTimer;
    AITimer StealthPointUpdateTimer;
    CombatBlackboard* pCombatBlackboard;
    float fMemberTotalHealth;
    float fMemberWeightedDPS;
    float fMemberCombatStrength;
    float fTargetTotalHealth;
    float fTargetWeightedDPS;
    float fTargetCombatStrength;
    unsigned int uiSearchCount;
    BSTSmartPointer<BSPathingLOSGridMap, BSTSmartPointerIntrusiveRefCount> spPathingLOSGridMap;
    AITimer SearchUpdateTimer;
    AITimer SearchAreaUpdateTimer;
    AITimeStamp fSearchStartedTimeStamp;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hSearchingMember;
    BGSWorldLocation SearchCenter;
    float fSearchRadius;
    BSTArray<CombatSearchLocation, BSTArrayHeapAllocator> SearchLocations;
    BSTArray<CombatSearchDoor, BSTArrayHeapAllocator> SearchTeleportDoors;
    unsigned int uiInitializedMemberCount;
    unsigned int uiFleeingMemberCount;
    unsigned int uiNonFleeingMemberCount;
    char cCombatMusicState;
    mutable BSReadWriteLock Lock;
};

// src: PC_PDB_2019 0x141024b30
// @f4-second-body 0x141024b30
float CombatSearchLocation::GetBaseScore() const { return pCombatSearchLocationScoreArray[eType]->uValue.f; }

// src: PC_PDB_2019 0x141024b50
// @f4-second-body 0x141024b50
float CombatSearchLocation::GetScore() const
{
    if (!QValid())
        return real_bf800000;
    return GetBaseScore() - (AITimer_fTimer - fTimeStamp.fTimeStamp);
}

// src: PC_PDB_2019 0x14102d2e0
bool CombatGroup::FindSearchLocation(Actor* apMember, unsigned int auiMinPriority, CombatSearchLocation& arSearchLocation, float afMinTime, float afMaxTime) const
{
    bool bFound = false;
    if (afMinTime < afMaxTime)
    {
        CombatController* pCombatController = apMember->pCombatController;
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hmember = apMember->GetActorHandle();
        const float fRadius = apMember->GetRadius();
        const float fSpeed = CombatPath::CalculateSpeed(apMember, CombatPath::SPEED_RUN);
        float fBestScore = pCombatSearchLocationPriorityScoreArray[auiMinPriority]->uValue.f;
        unsigned int uiBestIndex = -1;

        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(Lock);
        for (unsigned int uiIndex = 0; uiIndex < SearchLocations.QSize(); ++uiIndex)
        {
            const CombatSearchLocation& rSearchLocation = SearchLocations[uiIndex];
            if (!rSearchLocation.QValid())
                continue;

            const float fScore = rSearchLocation.GetScore();
            if (fScore < fBestScore)
                continue;
            if (rSearchLocation.QTimeStamp() < afMinTime || rSearchLocation.QTimeStamp() >= afMaxTime)
                continue;

            if (pCombatController && !pCombatController->CheckMovement(rSearchLocation.WorldLoc, rSearchLocation.fRadius))
                continue;

            const float fDistanceSquared = CombatUtilities::CalculateDistanceSquared(apMember, rSearchLocation.WorldLoc.Point);  // Q14: the squared distance to the candidate location, kept for the bytes (695 B with it, 689 B with the distance call inlined into the threat check; the PDB lists no such local)
            if (BSTSingletonSDMBase_pinstanceS_CombatThreatMap->CheckLocationForThreats(hmember, rSearchLocation.WorldLoc.Point, fRadius,
                                                       sqrtf(fDistanceSquared) / fSpeed))
                continue;

            uiBestIndex = uiIndex;
            fBestScore = fScore;
        }

        if (uiBestIndex != -1)
        {
            arSearchLocation = SearchLocations[uiBestIndex];
            bFound = true;
        }
    }
    return bFound;
}
}   // namespace ns_CombatGroup_FindSearchLocation
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
